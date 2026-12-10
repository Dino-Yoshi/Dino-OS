# DinoOS - Making a simple OS for CS421

Name: Darien Chau
Course: CS421 - Operating Systems
Professor: Ahmed Banafa
Project: DinoOS

# Purpose

This project demonstrates the development of the most basic fundamentals that an OS should have.
- Shell Prompt
- Useful Commands: help, clear, mem, cpu, echo, about

All of those things above take managing input and output using C and its headers.

# Implementation

DinoOS uses 32-bit x86 and Multiboot 1 Boot Protocol.

The following languages were used:
- Make
- C
- Assembly (ASM)

The architecture is as follows:
- linker.ld : responsible for taking the compiled object files into the kernel in which qemu can boot from.
- io.h : responsible for providing us to manipulate input and output streams for kernel.c
- entry.asm : responsible for defining the specific instructions to launch the kernel and OS.
- Makefile : responsible for bundling/targeting assembling, compiling, and linking through `make run`. Helps with clean up using `make clean`.
- kernel.c : responsible for providing the logic on how the hardware should be utilized to execute the OS's list of services.

# Functionality

- The Operating System accomplishes the following:
    - Start-Up Message
    - `help` : command that shows all possible commands on the OS.
    - `clear` : command that resets all drawn elements.
    - `mem` : command that shows the lower and upper bound memory.
    - `cpu` : command that shows the cpu provider.
    - `echo` : command that outputs the inputted string.
    - `about` : command that displays the OS name and version.
    - A fully functioning shell prompt and CLI.

- Additionally does the following:
    - Cursor Sync
    - Scrolling Pane
    - Bounded Input
    - Backspace

# Build

make clean && make run

# Code Amount (Excludes Comments and Blank Lines)

For the entire implementation of the OS:
- 198 lines.

For everything, including the build configuration:
- 220 lines.

# AI Disclosure

**Use of Artificial Intelligence**

I used ChatGPT as a technical learning and development assistant throughout this project. Its primary purpose was to make the provided operating system development concepts more accessible and digestible, break down implementation into manageable steps, and assist with debugging. I wrote, integrated, compiled, and tested the implementation myself, using a combination of conceptual guidance and technical explanations where necessary.
