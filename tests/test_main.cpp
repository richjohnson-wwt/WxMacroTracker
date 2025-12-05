#include <iostream>
#include <cstdio>
#include "database.h"

int main() {
    std::cout << "Running MyWxMacros Database Tests..." << std::endl;

    // Use a test database
    std::string testDbPath = "test_macros.db";
    std::remove(testDbPath.c_str());  // Clean up any existing test db

    Database db(testDbPath);
    int testsPassed = 0;
    int totalTests = 0;

    // Test 1: Add and retrieve food
    totalTests++;
    std::cout << "Test 1: Add and retrieve food... ";
    Food food;
    food.name = "Test Chicken";
    food.carbs = 0.0;
    food.fiber = 0.0;
    food.protein = 25.0;
    food.fat = 3.5;
    food.calories = 165.0;

    if (db.addFood(food)) {
        auto foods = db.getAllFoods();
        if (foods.size() == 1 && foods[0].name == "Test Chicken" &&
            foods[0].protein == 25.0 && foods[0].fiber == 0.0) {
            std::cout << "PASSED" << std::endl;
            testsPassed++;
        } else {
            std::cout << "FAILED" << std::endl;
        }
    } else {
        std::cout << "FAILED (could not add food)" << std::endl;
    }

    // Test 2: Add and retrieve meal with net carbs
    totalTests++;
    std::cout << "Test 2: Add and retrieve meal with net carbs... ";

    // First add a food
    Food broccoli;
    broccoli.name = "Test Broccoli";
    broccoli.carbs = 7.0;
    broccoli.fiber = 2.5;  // High fiber content
    broccoli.protein = 3.0;
    broccoli.fat = 0.5;
    broccoli.calories = 35.0;

    if (db.addFood(broccoli)) {
        // Get the food back to get its ID
        auto foods = db.getAllFoods();
        if (foods.size() >= 1) {
            broccoli = foods.back(); // Get the last added food

            // Add meal
            Meal meal;
            meal.name = "Breakfast";
            meal.date = "2025-12-04";
            meal.foods.emplace_back(broccoli, 100.0, 1.0);  // food, quantity in grams, serving size

            if (db.addMeal(meal)) {
                auto meals = db.getMealsByDate("2025-12-04");
                if (meals.size() >= 1 && meals.back().name == "Breakfast") {
                    double netCarbs = meals.back().getNetCarbs();
                    double totalProtein = meals.back().getTotalProtein();

                    // Check if net carbs calculation is correct (7g carbs - 2.5g fiber = 4.5g net carbs)
                    if (abs(netCarbs - 4.5) < 0.01 && abs(totalProtein - 3.0) < 0.01) {
                        std::cout << "PASSED" << std::endl;
                        testsPassed++;
                    } else {
                        std::cout << "FAILED (net carbs: " << netCarbs << ", protein: " << totalProtein << ")" << std::endl;
                    }
                } else {
                    std::cout << "FAILED (could not retrieve meal)" << std::endl;
                }
            } else {
                std::cout << "FAILED (could not add meal)" << std::endl;
            }
        } else {
            std::cout << "FAILED (could not retrieve food)" << std::endl;
        }
    } else {
        std::cout << "FAILED (could not add broccoli)" << std::endl;
    }

    // Clean up
    std::remove(testDbPath.c_str());

    std::cout << std::endl << "Test Results: " << testsPassed << "/" << totalTests << " tests passed" << std::endl;

    if (testsPassed == totalTests) {
        std::cout << "🎉 All tests passed! Database functionality is working correctly." << std::endl;
        return 0;
    } else {
        std::cout << "❌ Some tests failed. Please check the database implementation." << std::endl;
        return 1;
    }
}
