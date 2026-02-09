# opencv-gsoc-2026-demo
# Native C++ Tokenizer for OpenCV DNN (GSoC 2026 Demo)

> **Proposal Prototype for Google Summer of Code 2026** > **Organization:** OpenCV  
> **Idea:** Better LLMs support in OpenCV (Native Tokenization)

![Demo Run Screenshot](demo_screenshot.png) 
*(Note: Replace `demo_screenshot.png` with your actual screenshot file name)*

## 📖 Introduction
This repository contains a lightweight, **zero-dependency C++ implementation** of the Byte Pair Encoding (BPE) algorithm. It serves as a proof-of-concept (PoC) for my GSoC 2026 proposal: **"Native Tokenization Support for Efficient LLM Inference in OpenCV DNN"**.

The goal is to demonstrate how to implement tokenizer logic natively in C++ (using STL `std::map`, `std::vector`), eliminating the need for Python dependencies (like `tiktoken` or `transformers`) when deploying LLMs on edge devices.

## ✨ Features
* **Pure C++:** No external libraries (no Boost, no Python headers). Standard C++11/14.
* **BPE Logic:** Implements the core "Merge" and "Rank" logic used in GPT-2/3 tokenizers.
* **Vocabulary Parsing:** Custom parser for loading vocabulary files and merge rules.
* **Efficient:** Uses `std::unordered_map` for O(1) lookups and `std::vector` for token storage.

## 🚀 How to Build & Run

### Prerequisites
* A C++ Compiler (GCC, Clang, or MSVC)
* Standard C++ Library

### Compilation (g++)
```bash
g++ -o tokenizer main.cpp
./tokenizer
