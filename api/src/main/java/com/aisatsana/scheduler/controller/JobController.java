package com.aisatsana.scheduler.controller;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.http.client.SimpleClientHttpRequestFactory;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.client.RestClient;
import org.springframework.web.client.RestClientException;
import org.springframework.web.client.RestClientResponseException;

import tools.jackson.databind.JsonNode;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;

@RestController
@RequestMapping("/api/jobs")
public class JobController {
    private final RestClient scheduler;

    public JobController(@Value("${scheduler.url:http://127.0.0.1:8080}") String url) {
        var factory = new SimpleClientHttpRequestFactory();
        factory.setConnectTimeout(2000);
        factory.setReadTimeout(5000);
        scheduler = RestClient.builder().baseUrl(url).requestFactory(factory).build();
    }

    @PostMapping(consumes = MediaType.APPLICATION_JSON_VALUE)
    public ResponseEntity<String> submit(@RequestBody String payload) {
        return scheduler.post().uri("/submit").contentType(MediaType.APPLICATION_JSON)
                .body(payload).retrieve().toEntity(String.class);
    }

    record Submission(Integer jobId) {}

    @PostMapping(value = "/batch", consumes = MediaType.APPLICATION_JSON_VALUE)
    public ResponseEntity<?> batch(@RequestBody List<JsonNode> jobs) {
        if (jobs.isEmpty() || jobs.size() > 100) {
            return ResponseEntity.badRequest().body(Map.of("message", "Submit 1 to 100 jobs."));
        }
        for (int i = 0; i < jobs.size(); i++) {
            var job = jobs.get(i);
            if (job == null || !job.path("type").isString() || job.get("type").asString().isBlank()
                    || !job.hasNonNull("data")) {
                return ResponseEntity.badRequest().body(Map.of("message",
                        "Job " + (i + 1) + " needs a type and data."));
            }
        }

        var results = new ArrayList<Map<String, Object>>();
        for (var job : jobs) {
            try {
                var receipt = scheduler.post().uri("/submit").contentType(MediaType.APPLICATION_JSON)
                        .body(job.toString()).retrieve().body(Submission.class);
                if (receipt == null || receipt.jobId() == null) {
                    results.add(Map.of("error", "Missing scheduler receipt. Dispatch unconfirmed."));
                } else {
                    results.add(Map.of("jobId", receipt.jobId()));
                }
            } catch (RestClientResponseException error) {
                results.add(Map.of("error", "Scheduler rejected job (HTTP " + error.getStatusCode().value() + ")."));
            } catch (RestClientException error) {
                results.add(Map.of("error", "Scheduler unavailable. Dispatch unconfirmed."));
                while (results.size() < jobs.size()) {
                    results.add(Map.of("error", "Skipped because the scheduler was unavailable."));
                }
                break;
            }
        }
        return ResponseEntity.ok(results);
    }

    @GetMapping("/{id}/status")
    public ResponseEntity<String> status(@PathVariable int id) {
        return scheduler.get().uri("/status/{id}", id).retrieve().toEntity(String.class);
    }

    @GetMapping("/{id}/result")
    public ResponseEntity<String> result(@PathVariable int id) {
        return scheduler.get().uri("/result/{id}", id).retrieve().toEntity(String.class);
    }

    @ExceptionHandler(RestClientException.class)
    public ResponseEntity<Map<String, String>> handleError(RestClientException error) {
        if (error instanceof RestClientResponseException response) {
            return ResponseEntity.status(response.getStatusCode())
                    .body(Map.of("message", "The scheduler could not process this request."));
        }
        return ResponseEntity.status(503).body(Map.of("message", "Scheduler unavailable. Check that the C++ scheduler is running."));
    }
}
