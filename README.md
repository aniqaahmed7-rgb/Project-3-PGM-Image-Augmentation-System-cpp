# PGM Image Dataset System

## Overview

The PGM Image Dataset System is a C++ console-based application that manages grayscale PGM (Portable GrayMap) image datasets.

The project allows users to load images, perform image augmentation, analyze dataset statistics, and save modified images.

The project is developed using dynamic memory allocation and pointer-based data structures without using STL containers such as vector.

---

## Features

- Load complete dataset from dataset.txt
- Display dataset statistics
- Find image category with maximum and minimum images
- Brightness Adjustment
- Noise Injection
- Horizontal Flip
- Vertical Flip
- Image Rotation (90°, 180°, 270°)
- Image Normalization
- Save Modified PGM Images
- Add New Images
- Delete Existing Images

---

## Technologies Used

- C++
- Dynamic Memory Allocation
- File Handling
- PGM Image Processing
- Pointer Manipulation

---

## How to Compile

Using g++

```bash
g++ main.cpp -o project
```

Run

```bash
project.exe
```

or

```bash
./project
```

---

## Menu

1. Display Statistics
2. Min / Max Analysis
3. Brightness Adjustment
4. Noise Injection
5. Flip Image
6. Rotate Image
7. Normalize Image
8. Save PGM File
9. Add Image
10. Delete Image
11. Exit

---

## Image Augmentations

### Brightness

Changes pixel intensity by adding or subtracting a brightness factor.

---

### Noise Injection

Adds random noise values between -20 and +20.

---

### Flipping

- Horizontal
- Vertical

---

### Rotation

Supports

- 90°
- 180°
- 270°

Clockwise and Anti-clockwise.

---

### Normalization

Normalizes pixel values between 0 and 1 using

```
(x - xmin) / (xmax - xmin)
```

---

## Author

Aniqa Ahmed

Software Engineering Student
FAST NUCES