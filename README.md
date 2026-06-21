# Image Filter Studio

![Demo Image](Demo.png)

A console-based image filtering application written in C++. Users can register, log in, load images, build multi-filter pipelines, and save the processed results as PNG files. An admin interface allows managing the filter catalog and customer accounts.

---

## Features

- **User authentication**: customer registration with CNIC and password validation, login with lockout after 3 failed attempts
- **Admin panel**: manage customers (block/delete), manage the filter catalog (enable/disable filters), view all sessions
- **Filter pipeline**: chain multiple filters in sequence and preview each step as an ASCII render in the terminal
- **Image I/O**: load JPG/PNG files or generate a built-in test pattern; save results as PNG
- **Session history**: every completed session is logged and viewable per user

### Available Filters

| ID | Name | Category |
|----|------|----------|
| 1 | Grayscale | Pixel Transform |
| 2 | Invert / Negative | Pixel Transform |
| 3 | Brightness Adjust (+30) | Pixel Transform |
| 4 | Box Blur (3×3) | Spatial Filter |
| 5 | Contrast Stretch | Pixel Transform |
| 6 | Red Channel Only | Pixel Transform |
| 7 | Green Channel Only | Pixel Transform |
| 8 | Blue Channel Only | Pixel Transform |
| 9 | Flip Horizontal | Geometric |
| 10 | Flip Vertical | Geometric |

---

## Project Structure

```
ImageFilterStudio/
├── core/               # Pixel and Image classes, Saveable interface
├── filters/            # Filter base class and all filter implementations
├── managers/           # CustomerManager, CatalogManager, SessionManager, ImageManager
├── session/            # FilterSession (pipeline management)
├── users/              # User base class, Customer, Admin, CustomerUser
├── stb/                # stb_image and stb_image_write (header-only, public domain)
├── data/               # Persistent data files (customers, sessions, catalog, blocked)
├── main.cpp
└── Makefile
```

---

## Prerequisites

- A C++17 compatible compiler, GCC (g++) recommended
- On Windows: [MSYS2 / UCRT64](https://www.msys2.org/) or MinGW-w64
- On Linux/macOS: g++ available via your package manager (`sudo apt install g++` or `brew install gcc`)
- `make` utility

---

## Compiling and Running Locally

### Linux / macOS

```bash
# Clone the repository
git clone https://github.com/your-username/ImageFilterStudio.git
cd ImageFilterStudio

# Compile
make

# Run
./FilterStudio
```

### Windows (MSYS2 / UCRT64)

Open the UCRT64 terminal from MSYS2 and run:

```bash
# Clone the repository
git clone https://github.com/your-username/ImageFilterStudio.git
cd ImageFilterStudio

# Compile
make

# Run
./FilterStudio.exe
```

### Cleaning build artifacts

```bash
make clean
```

> **Note:** The `data/` directory must exist before running. The application reads and writes `customers.txt`, `sessions.txt`, `catalog.txt`, and `blocked.txt` from that folder. These files are included in the repository with default values.

---

## Demo

### 1. Main Menu

On launch you are presented with the main menu:

```
+------------------------------------------+
|          IMAGE FILTER STUDIO             |
+------------------------------------------+
|  1. Admin Login                          |
|  2. Customer Login                       |
|  3. New Customer? Register here          |
|  4. Exit                                 |
+------------------------------------------+
```

### 2. Customer Registration

Select option 3 and fill in your details:

```
=== Customer Registration ===
Full Name: Ali Hassan
CNIC (13 digits): 1234512345678
Password (9 chars, 1 uppercase, 1 digit): Secret123
Confirm Password: Secret123
Gender (M/F/Other): M
Phone: 12345678912
City: none

Registration successful! You can now log in.
```

### 3. Applying a Filter Pipeline

After logging in, select **Load Image & Apply Filters**. Load a file or use the test pattern, then build your pipeline. Two images have already been provided for testing:

```
=== Build Filter Pipeline ===
Enter filter ID to add (0 to finish): 1
Added: Grayscale
Pipeline: [ Grayscale ]

Enter filter ID to add (0 to finish): 4
Added: Box Blur (3x3)
Pipeline: [ Grayscale>Box Blur (3x3) ]

Enter filter ID to add (0 to finish): 0

Pipeline finalised. 2 filter(s) ready to apply.
```

Each filter displays an ASCII preview of the image after it is applied, letting you see the effect directly in the terminal.

### 4. Saving the Result

```
Pipeline complete.
Save result? (y/n): y
Saving as PNG to: 3520212345678_20260601_143000.png
Image saved successfully.
Session recorded in sessions.txt.
```

The output PNG is saved to the project root and can be opened in any image viewer.

### 5. Admin Panel

Log in with admin credentials to access customer and catalog management. By default the Admin CNIC is **"0000000000000"** and the default password is **"Admin1234"**. You can change these in **admin.cpp**.

```
+------------------------------------------+
|           ADMIN PANEL                    |
+------------------------------------------+
|  1. Manage Customers                     |
|  2. Manage Filter Catalog                |
|  3. View All Sessions                    |
|  4. Logout                               |
+------------------------------------------+
```

---

## Dependencies

- [stb_image](https://github.com/nothings/stb): public domain, header-only image loading
- [stb_image_write](https://github.com/nothings/stb): public domain, header-only image writing

No external libraries need to be installed. Both stb headers are bundled in the `stb/` directory.

---

