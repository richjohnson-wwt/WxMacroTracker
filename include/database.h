#pragma once

#include <sqlite3.h>
#include <string>
#include <vector>
#include <memory>

struct Food {
    int id = 0;
    std::string name;
    double quantity = 100.0;  // serving size quantity
    std::string unit = "g";    // serving size unit (g, mL, oz, etc.)
    double carbs = 0.0;       // grams per serving
    double protein = 0.0;     // grams per serving
    double fat = 0.0;         // grams per serving
    double calories = 0.0;    // per serving
    double fiber = 0.0;       // grams per serving

    double getTotalMacros() const { return carbs + protein + fat; }

    // Convert per-serving values to per-100g values for calculations
    double getCarbsPer100g() const { return (carbs / quantity) * 100.0; }
    double getProteinPer100g() const { return (protein / quantity) * 100.0; }
    double getFatPer100g() const { return (fat / quantity) * 100.0; }
    double getCaloriesPer100g() const { return (calories / quantity) * 100.0; }
    double getFiberPer100g() const { return (fiber / quantity) * 100.0; }
};

struct Meal {
    int id = 0;
    std::string date;  // YYYY-MM-DD
    std::string name;  // e.g., "Breakfast", "Lunch"
    std::vector<std::tuple<Food, double, double>> foods;  // food, quantity in grams, serving size

    double getTotalCarbs() const;
    double getNetCarbs() const;
    double getTotalProtein() const;
    double getTotalFat() const;
    double getTotalCalories() const;
};

class Database {
public:
    Database(const std::string& dbPath);
    ~Database();

    // Database operations
    bool createTables();
    bool addFood(const Food& food);
    bool updateFood(const Food& food);
    bool deleteFood(int id);
    std::vector<Food> getAllFoods();
    Food getFoodById(int id);

    bool addMeal(const Meal& meal);
    bool updateMeal(const Meal& meal);
    bool deleteMeal(int id);
    std::vector<Meal> getMealsByDate(const std::string& date);
    Meal getMealById(int id);

private:
    sqlite3* db = nullptr;
    bool executeSQL(const std::string& sql);
    std::vector<std::vector<std::string>> querySQL(const std::string& sql);
};
