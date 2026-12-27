# Operating Systems, Security, and Networks

## Module Information

- Module Code: ST5003CMD
- Author: Biraj Sharma Chapagain
- Academic Intake: September 2026
- Institution: Softwarica College of IT & E-Commerce
- Affiliated University: Coventry University

## Overview

This repository contains practical implementations, experimental
results and supporting documentation for eight operating system
laboratories using C and Linux.

## Laboratory Structure

| Lab | Topic |
|-----|-------|
| Lab 1 | GCC Compilation Stages |
| Lab 2 | Source Code to Running Process |
| Lab 3 | Process Creation with fork() |
| Lab 4 | Thread Creation and Management |
| Lab 5 | CPU Scheduling Algorithms |
| Lab 6 | Process Synchronisation |
| Lab 7 | Deadlock Detection and Avoidance |
| Lab 8 | Memory Management and Page Replacement |

## Experimental Environment

| Component | Specification |
|-----------|---------------|
| Operating System | Ubuntu 26.04.1 LTS |
| Linux Kernel | 7.0.0-48-generic |
| Virtualisation | Oracle VirtualBox |
| Programming Language | C |
| Compiler | GCC 15.2.0 |
| GNU Make | 4.4.1 |
| GNU Binutils | 2.46 |
| Git | 2.53.0 |

## Repository Structure

- Lab_1 to Lab_8 — Laboratory source code and exercises
- Screenshots — Practical execution evidence
- Results — Experimental outputs and calculations
- Diagrams — Technical diagrams and scheduling charts
- Documentation — Supporting coursework documentation

## Compilation

Compile a standard C program using:

    gcc -Wall -Wextra program.c -o program

Compile a multithreaded C program using:

    gcc -Wall -Wextra program.c -o program -pthread

Execute the compiled program using:

    ./program

## Academic Purpose

This repository is maintained for individual academic coursework,
experimental investigation and version control.
