# MyWxMacros - Keto Macro Tracker

A comprehensive desktop application for tracking macronutrients on a ketogenic diet, built with C++, wxWidgets, and SQLite.

## Features

### 🥑 Keto-Optimized Tracking
- **Net Carbs Calculation**: Automatically subtracts fiber from total carbs
- **Comprehensive Database**: 34+ pre-loaded keto-friendly foods with serving sizes
- **Serving Size Units**: Support for grams (g) and milliliters (mL)
- **Precise Portion Control**: Track exact portions with realistic serving sizes
- **Real-time Totals**: Daily macro summaries update instantly

### 📊 Three Main Tabs

#### 1. My Diary
- Log daily meals with serving size control
- View meals with net carbs, protein, fat, and calories
- Daily totals summary box
- Quick food logging from the Foods tab

#### 2. Foods
- Comprehensive food database management
- Add, edit, and delete food entries
- Quick "Log It" button for instant meal logging
- All macro nutrients: carbs, fiber, protein, fat, calories

#### 3. Recipes (Coming Soon)
- Meal template system
- Save favorite combinations
- Quick meal creation

## Database Setup

### Using the Pre-populated Database

The `mymacros.sql` file contains a complete keto food database. To initialize:

```bash
# Initialize database with keto foods
sqlite3 macros.db < mymacros.sql

# Verify foods were loaded
sqlite3 macros.db "SELECT COUNT(*) FROM foods;"
# Should return: 34

# after updating the mymacros.sql

rm -f macros.db && sqlite3 macros.db < mymacros.sql && sqlite3 macros.db "SELECT name, quantity, unit, carbs, protein, fat, calories FROM foods WHERE name LIKE '%Egg%';"
```

### Food Database Contents

**Dairy & Creams**: Heavy Cream, Butter, Sour Cream, Cream Cheese, Cheddar Cheese

**Proteins**: Ground Beef, Chicken Breast, Salmon, Eggs, Bacon, Tuna, Pork Chops

**Oils & Fats**: MCT Oil, Olive Oil, Avocado Oil, Coconut Oil

**Vegetables**: Avocado, Broccoli, Spinach, Cauliflower, Zucchini, Asparagus, Green Beans, Cucumber

**Nuts & Seeds**: Almonds, Macadamia Nuts, Pecans, Chia Seeds, Flax Seeds

**Beverages**: Coffee, Diet Soda, Water

**Sweeteners**: Erythritol, Stevia

## Building & Running

### Prerequisites
- C++17 compiler
- CMake 3.10+
- wxWidgets 3.2+
- SQLite3

### Build Instructions

```bash
# Install dependencies (macOS with Homebrew)
brew install wxwidgets sqlite3 cmake

# Clone and build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make

# Run the application
./MyWxMacros
```

### Development Setup

```bash
# Install Conan for dependency management
pip install conan

# Install dependencies
conan install . --output-folder=build --build=missing

# Build with Conan toolchain
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake
make
```

## Usage Guide

### Adding Foods
1. Go to the "Foods" tab
2. Click "Add Food"
3. Enter all macro details (carbs, fiber, protein, fat, calories)
4. Net carbs are calculated automatically

### Logging Meals
1. Go to "My Diary" tab
2. Click "Add Meal"
3. Enter meal name
4. Select foods and specify serving sizes
5. View real-time macro calculations

### Quick Logging
1. In "Foods" tab, select any food
2. Click "Log It"
3. Enter serving size
4. Food is instantly added to today's diary

## Database Schema

```sql
-- Foods table with serving sizes
CREATE TABLE foods (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    quantity REAL NOT NULL DEFAULT 100.0,    -- serving size quantity
    unit TEXT NOT NULL DEFAULT 'g',          -- serving size unit (g, mL, etc.)
    carbs REAL NOT NULL DEFAULT 0.0,         -- grams per serving
    protein REAL NOT NULL DEFAULT 0.0,       -- grams per serving
    fat REAL NOT NULL DEFAULT 0.0,           -- grams per serving
    calories REAL NOT NULL DEFAULT 0.0,      -- per serving
    fiber REAL NOT NULL DEFAULT 0.0          -- grams per serving
);

-- Meals table
CREATE TABLE meals (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    date TEXT NOT NULL,
    name TEXT NOT NULL
);

-- Meal-Food relationships with serving sizes
CREATE TABLE meal_foods (
    meal_id INTEGER,
    food_id INTEGER,
    quantity REAL NOT NULL,        -- grams
    serving_size REAL NOT NULL DEFAULT 1.0,
    FOREIGN KEY (meal_id) REFERENCES meals(id),
    FOREIGN KEY (food_id) REFERENCES foods(id),
    PRIMARY KEY (meal_id, food_id)
);
```

## Contributing

Feel free to add more foods to `mymacros.sql` or improve the application features. The database is designed to be easily extensible for additional keto foods and future features.

## License

This project is open source and available under the MIT License.
