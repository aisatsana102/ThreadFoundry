package com.aisatsana.scheduler.controller;

import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.http.client.SimpleClientHttpRequestFactory;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.client.RestClient;
import org.springframework.web.client.RestClientException;
import org.springframework.web.client.RestClientResponseException;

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
