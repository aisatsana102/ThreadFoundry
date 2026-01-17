package com.aisatsana.scheduler.controller;

import org.springframework.stereotype.Controller;
import org.springframework.web.bind.annotation.GetMapping;

@Controller
public class MainController {

    public MainController() {
        System.out.println("MainController loaded");
    }

    @GetMapping("/")
    public String index() {
        return "index";
    }
}

