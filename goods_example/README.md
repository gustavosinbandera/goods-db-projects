# Clinical Records App – GOODS Database

User registration and clinical history management using [GOODS](http://www.garret.ru/goods.html) (Generic Object Oriented Database System).

## Project Structure

```
goods_example/
├── app/
│   └── main.cpp              # Entry point and interactive menu
├── config/
│   └── database.cfg          # Database connection config
├── database/
│   ├── app_database.hpp/cpp  # Root storage – users container and CRUD
├── entities/
│   ├── user.hpp/cpp          # User entity (name, phone, email)
│   ├── clinical_entry.hpp/cpp    # Single clinical entry (disease/medication/note)
│   └── clinical_record.hpp/cpp   # Clinical history record per user
├── build/                    # Object files (generated)
├── Makefile.mingw
└── README.md
```

## Features

- **Users**: Register, list, edit, delete users (name, phone, email)
- **Clinical history** per user:
  - Add diseases
  - Add medications
  - Add notes
  - List all entries
  - Remove entries
- **Clear database**: Empty all data with confirmation

## Requirements

- **GOODS 3.20** – [Download](http://www.garret.ru/goods-320.zip)
- C++ compiler (MinGW/g++)
- GOODS server (`goodsrv`) running

## Build

```bash
# Windows (MinGW)
set GOODS_HOME=C:\cursor\goods
mingw32-make -f Makefile.mingw
```

## Run

1. Start the GOODS server (separate terminal):
   ```bash
   goodsrv config/database.cfg
   ```

2. Run the app:
   ```bash
   .\clinical_records.exe
   ```

## Design

| Component       | Responsibility                                      |
|-----------------|------------------------------------------------------|
| `User`          | Entity: name, phone, email, clinical record          |
| `ClinicalEntry` | Single entry: type (disease/medication/note), description, date |
| `ClinicalRecord`| Container of clinical entries per user               |
| `AppDatabase`   | Root object: users list and CRUD operations          |

## License

Sample code – free to use. GOODS is under MIT license.
