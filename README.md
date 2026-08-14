# Computer Accessories Store Management System

A console-based inventory and billing system for a computer accessories store, written in C++. It lets a store admin manage stock and process customer purchases from a simple text-menu interface, with data persisted to local files between sessions.

## Features

- **Admin login** — username/password gate before accessing the system
- **Product management** — add, remove, update, display, and search products (ID, name, price, quantity)
- **Billing** — buy products, auto-generate a bill with a unique purchase ID and date, and view past bills
- **Sales reporting** — generate a summary report of sales
- **Persistence** — products and bills are saved to `products.txt` and `bill.txt` and reloaded on startup

## Getting Started

### Prerequisites

- A C++ compiler (e.g. g++/MinGW on Windows)

### Build

```bash
g++ -o Project Project.cpp
```

### Run

```bash
./Project
```

Default login credentials (set in code):

- **Username:** `admin`
- **Password:** `1234`

## Project Structure

```
Project.cpp     # Main source file (Store class: login, menu, CRUD, billing, reporting)
products.txt    # Persisted product inventory
bill.txt        # Persisted bill/purchase history
```

## Notes

This was built as a college summer project to practice core C++ concepts — classes, file I/O, and simple menu-driven program design.
