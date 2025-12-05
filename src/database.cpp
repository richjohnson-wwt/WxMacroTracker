#include "database.h"
#include <iostream>
#include <sstream>

Database::Database(const std::string& dbPath) {
    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        db = nullptr;
    } else {
        createTables();
    }
}

Database::~Database() {
    if (db) {
        sqlite3_close(db);
    }
}

bool Database::createTables() {
    const std::string createFoodsTable = R"(
        CREATE TABLE IF NOT EXISTS foods (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            quantity REAL NOT NULL DEFAULT 100.0,
            unit TEXT NOT NULL DEFAULT 'g',
            carbs REAL NOT NULL DEFAULT 0.0,
            protein REAL NOT NULL DEFAULT 0.0,
            fat REAL NOT NULL DEFAULT 0.0,
            calories REAL NOT NULL DEFAULT 0.0,
            fiber REAL NOT NULL DEFAULT 0.0
        );
    )";

    const std::string createMealsTable = R"(
        CREATE TABLE IF NOT EXISTS meals (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            date TEXT NOT NULL,
            name TEXT NOT NULL
        );
    )";

    const std::string createMealFoodsTable = R"(
        CREATE TABLE IF NOT EXISTS meal_foods (
            meal_id INTEGER,
            food_id INTEGER,
            quantity REAL NOT NULL,
            serving_size REAL NOT NULL DEFAULT 1.0,
            FOREIGN KEY (meal_id) REFERENCES meals(id),
            FOREIGN KEY (food_id) REFERENCES foods(id),
            PRIMARY KEY (meal_id, food_id)
        );
    )";

    return executeSQL(createFoodsTable) &&
           executeSQL(createMealsTable) &&
           executeSQL(createMealFoodsTable);
}

bool Database::executeSQL(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

std::vector<std::vector<std::string>> Database::querySQL(const std::string& sql) {
    std::vector<std::vector<std::string>> results;
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << std::endl;
        return results;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::vector<std::string> row;
        int cols = sqlite3_column_count(stmt);
        for (int i = 0; i < cols; ++i) {
            const char* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
            row.push_back(text ? text : "");
        }
        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    return results;
}

bool Database::addFood(const Food& food) {
    std::stringstream ss;
    ss << "INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('"
       << food.name << "', " << food.quantity << ", '" << food.unit << "', "
       << food.carbs << ", " << food.protein << ", " << food.fat << ", "
       << food.calories << ", " << food.fiber << ");";
    return executeSQL(ss.str());
}

bool Database::updateFood(const Food& food) {
    std::stringstream ss;
    ss << "UPDATE foods SET name='" << food.name << "', quantity=" << food.quantity
       << ", unit='" << food.unit << "', carbs=" << food.carbs
       << ", protein=" << food.protein << ", fat=" << food.fat
       << ", calories=" << food.calories << ", fiber=" << food.fiber
       << " WHERE id=" << food.id << ";";
    return executeSQL(ss.str());
}

bool Database::deleteFood(int id) {
    std::stringstream ss;
    ss << "DELETE FROM foods WHERE id=" << id << ";";
    return executeSQL(ss.str());
}

std::vector<Food> Database::getAllFoods() {
    std::vector<Food> foods;
    auto results = querySQL("SELECT id, name, quantity, unit, carbs, protein, fat, calories, fiber FROM foods ORDER BY id;");
    for (const auto& row : results) {
        Food food;
        food.id = std::stoi(row[0]);
        food.name = row[1];
        food.quantity = std::stod(row[2]);
        food.unit = row[3];
        food.carbs = std::stod(row[4]);
        food.protein = std::stod(row[5]);
        food.fat = std::stod(row[6]);
        food.calories = std::stod(row[7]);
        food.fiber = std::stod(row[8]);
        foods.push_back(food);
    }
    return foods;
}

Food Database::getFoodById(int id) {
    std::stringstream ss;
    ss << "SELECT id, name, quantity, unit, carbs, protein, fat, calories, fiber FROM foods WHERE id=" << id << ";";
    auto results = querySQL(ss.str());
    if (!results.empty()) {
        const auto& row = results[0];
        Food food;
        food.id = std::stoi(row[0]);
        food.name = row[1];
        food.quantity = std::stod(row[2]);
        food.unit = row[3];
        food.carbs = std::stod(row[4]);
        food.protein = std::stod(row[5]);
        food.fat = std::stod(row[6]);
        food.calories = std::stod(row[7]);
        food.fiber = std::stod(row[8]);
        return food;
    }
    return Food{};
}

bool Database::addMeal(const Meal& meal) {
    // Insert meal
    std::stringstream ss;
    ss << "INSERT INTO meals (date, name) VALUES ('" << meal.date << "', '" << meal.name << "');";
    if (!executeSQL(ss.str())) return false;

    // Get the meal ID
    int mealId = sqlite3_last_insert_rowid(db);

    // Insert meal foods
    for (const auto& [food, quantity, servingSize] : meal.foods) {
        std::stringstream ss2;
        ss2 << "INSERT INTO meal_foods (meal_id, food_id, quantity, serving_size) VALUES ("
            << mealId << ", " << food.id << ", " << quantity << ", " << servingSize << ");";
        if (!executeSQL(ss2.str())) return false;
    }

    return true;
}

bool Database::updateMeal(const Meal& meal) {
    // Update meal
    std::stringstream ss;
    ss << "UPDATE meals SET date='" << meal.date << "', name='" << meal.name
       << "' WHERE id=" << meal.id << ";";
    if (!executeSQL(ss.str())) return false;

    // Delete existing meal foods
    std::stringstream ss2;
    ss2 << "DELETE FROM meal_foods WHERE meal_id=" << meal.id << ";";
    if (!executeSQL(ss2.str())) return false;

    // Insert new meal foods
    for (const auto& [food, quantity, servingSize] : meal.foods) {
        std::stringstream ss3;
        ss3 << "INSERT INTO meal_foods (meal_id, food_id, quantity, serving_size) VALUES ("
            << meal.id << ", " << food.id << ", " << quantity << ", " << servingSize << ");";
        if (!executeSQL(ss3.str())) return false;
    }

    return true;
}

bool Database::deleteMeal(int id) {
    // Delete meal foods first
    std::stringstream ss;
    ss << "DELETE FROM meal_foods WHERE meal_id=" << id << ";";
    if (!executeSQL(ss.str())) return false;

    // Delete meal
    std::stringstream ss2;
    ss2 << "DELETE FROM meals WHERE id=" << id << ";";
    return executeSQL(ss2.str());
}

std::vector<Meal> Database::getMealsByDate(const std::string& date) {
    std::vector<Meal> meals;
    std::stringstream ss;
    ss << "SELECT id, date, name FROM meals WHERE date='" << date << "';";
    auto mealResults = querySQL(ss.str());

    for (const auto& mealRow : mealResults) {
        Meal meal;
        meal.id = std::stoi(mealRow[0]);
        meal.date = mealRow[1];
        meal.name = mealRow[2];

        // Get foods for this meal
        std::stringstream ss2;
        ss2 << "SELECT f.id, f.name, f.carbs, f.protein, f.fat, f.calories, f.fiber, mf.quantity, mf.serving_size "
            << "FROM foods f JOIN meal_foods mf ON f.id = mf.food_id WHERE mf.meal_id=" << meal.id << ";";
        auto foodResults = querySQL(ss2.str());

        for (const auto& foodRow : foodResults) {
            Food food;
            food.id = std::stoi(foodRow[0]);
            food.name = foodRow[1];
            food.carbs = std::stod(foodRow[2]);
            food.protein = std::stod(foodRow[3]);
            food.fat = std::stod(foodRow[4]);
            food.calories = std::stod(foodRow[5]);
            food.fiber = std::stod(foodRow[6]);
            double quantity = std::stod(foodRow[7]);
            double servingSize = std::stod(foodRow[8]);
            meal.foods.emplace_back(food, quantity, servingSize);
        }

        meals.push_back(meal);
    }

    return meals;
}

Meal Database::getMealById(int id) {
    std::stringstream ss;
    ss << "SELECT id, date, name FROM meals WHERE id=" << id << ";";
    auto results = querySQL(ss.str());
    if (!results.empty()) {
        const auto& row = results[0];
        Meal meal;
        meal.id = std::stoi(row[0]);
        meal.date = row[1];
        meal.name = row[2];

        // Get foods
        std::stringstream ss2;
        ss2 << "SELECT f.id, f.name, f.carbs, f.protein, f.fat, f.calories, f.fiber, mf.quantity, mf.serving_size "
            << "FROM foods f JOIN meal_foods mf ON f.id = mf.food_id WHERE mf.meal_id=" << id << ";";
        auto foodResults = querySQL(ss2.str());

        for (const auto& foodRow : foodResults) {
            Food food;
            food.id = std::stoi(foodRow[0]);
            food.name = foodRow[1];
            food.carbs = std::stod(foodRow[2]);
            food.protein = std::stod(foodRow[3]);
            food.fat = std::stod(foodRow[4]);
            food.calories = std::stod(foodRow[5]);
            food.fiber = std::stod(foodRow[6]);
            double quantity = std::stod(foodRow[7]);
            double servingSize = std::stod(foodRow[8]);
            meal.foods.emplace_back(food, quantity, servingSize);
        }

        return meal;
    }
    return Meal{};
}

// Meal methods implementation
double Meal::getTotalCarbs() const {
    double total = 0.0;
    for (const auto& [food, quantity, servingSize] : foods) {
        total += food.carbs * (quantity / 100.0);  // assuming quantity is in grams
    }
    return total;
}

double Meal::getNetCarbs() const {
    double total = 0.0;
    for (const auto& [food, quantity, servingSize] : foods) {
        total += (food.carbs - food.fiber) * (quantity / 100.0);  // net carbs = carbs - fiber
    }
    return std::max(0.0, total);  // ensure non-negative
}

double Meal::getTotalProtein() const {
    double total = 0.0;
    for (const auto& [food, quantity, servingSize] : foods) {
        total += food.protein * (quantity / 100.0);
    }
    return total;
}

double Meal::getTotalFat() const {
    double total = 0.0;
    for (const auto& [food, quantity, servingSize] : foods) {
        total += food.fat * (quantity / 100.0);
    }
    return total;
}

double Meal::getTotalCalories() const {
    double total = 0.0;
    for (const auto& [food, quantity, servingSize] : foods) {
        total += food.calories * (quantity / 100.0);
    }
    return total;
}
