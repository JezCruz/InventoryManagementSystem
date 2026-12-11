# JEZ Inventory Management System

A console-based Inventory Management System developed in **C++17** as an academic project. The application helps an administrator manage product records, monitor stock levels, record stock movements, and review inventory information.

**Short name:** JEZ IMS  
**Language:** C++17  
**Platform:** Windows (MinGW-w64 / GCC)  
**Storage:** Local text files

---

## Features

- Admin login with a limited number of attempts.
- Inventory dashboard showing product types, total units, low-stock products, transaction count, and inventory value.
- Add, view, search, update, and delete product records.
- Automatically generated product IDs using the format `PRD-YYYYMMDD-0001`.
- Automatic Philippine Time (PHT) timestamps for product creation, updates, and transactions.
- Stock In and Stock Out operations with quantity validation.
- Low Stock Report based on each product's minimum stock level.
- Inventory valuation based on unit price multiplied by available quantity.
- Transaction history for initial stock, stock-in, and stock-out records.
- Currency formatting in Philippine pesos (₱), with comma separators and two decimal places.
- Persistent local storage using `products.txt` and `transactions.txt`.

## Requirements

- Windows
- Visual Studio Code (recommended editor)
- MinGW-w64 GCC compiler
- C++17-compatible compiler

## Build and Run

Open the project folder in VS Code, then run these commands in the terminal:

```powershell
g++ -std=c++17 -fexec-charset=UTF-8 -Wall -Wextra -pedantic main.cpp -o inventory.exe
.\inventory.exe
```

If the Philippine peso symbol does not display correctly in the terminal, switch the console code page to UTF-8 before running:

```powershell
chcp 65001
.\inventory.exe
```

## Demo Login

| Field | Value |
|---|---|
| Username | `admin` |
| Password | `admin123` |

These are demonstration credentials for the academic console application. Change them in the source code before using the program in any real environment.

## Product and Stock Information

Each product record stores:

- Product ID
- Product name
- Category
- Unit price
- Current quantity
- Minimum stock level
- Date created
- Last updated date

The minimum stock level is the threshold used by the Low Stock Report. A product is included when its current quantity is less than or equal to its minimum stock level. It is a warning threshold; it does not automatically replenish stock.

## Local Data Files

The application creates and uses these files in its working directory:

| File | Purpose |
|---|---|
| `products.txt` | Stores product records |
| `transactions.txt` | Stores stock and inventory transaction records |

Keep these files with the executable to retain the inventory data between runs. Back them up regularly.

## Main Menu

1. Dashboard
2. Add Product
3. View All Products
4. Search Product
5. Update Product
6. Delete Product
7. Stock In
8. Stock Out
9. Low Stock Report
10. Inventory Valuation
11. Transaction History
0. Exit

## Project Structure

```text
InventoryManagementSystem/
├── main.cpp
├── products.txt          # Generated when product data is saved
├── transactions.txt      # Generated when transaction data is saved
├── inventory.exe         # Generated after compilation
└── README.md
```

## Notes

- Product and transaction data are stored locally in plain-text files.
- The application uses Philippine Time (UTC+8) for displayed timestamps.
- The program is intended for learning and academic demonstration, not as a production-grade inventory platform.
