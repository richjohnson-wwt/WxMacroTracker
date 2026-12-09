/**
 * Database Module Tests
 * 
 * Tests for database CRUD operations on foods and meals.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "database.h"
#include <cstdio>
#include <filesystem>

using Catch::Approx;

// Helper function to create a fresh test database
class TestDatabase {
public:
    TestDatabase() : dbPath("test_macros_" + std::to_string(rand()) + ".db") {
        // Clean up any existing test database
        std::remove(dbPath.c_str());
        db = std::make_unique<Database>(dbPath);
    }
    
    ~TestDatabase() {
        db.reset();
        std::remove(dbPath.c_str());
    }
    
    Database& get() { return *db; }
    
private:
    std::string dbPath;
    std::unique_ptr<Database> db;
};

TEST_CASE("Database - Food CRUD Operations", "[database][food]") {
    TestDatabase testDb;
    Database& db = testDb.get();
    
    SECTION("Add and retrieve a single food") {
        Food chicken;
        chicken.name = "Chicken Breast";
        chicken.quantity = 100.0;
        chicken.unit = "g";
        chicken.carbs = 0.0;
        chicken.protein = 31.0;
        chicken.fat = 3.6;
        chicken.calories = 165.0;
        chicken.fiber = 0.0;
        
        REQUIRE(db.addFood(chicken));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        REQUIRE(foods[0].name == "Chicken Breast");
        REQUIRE(foods[0].protein == Approx(31.0));
        REQUIRE(foods[0].fat == Approx(3.6));
        REQUIRE(foods[0].calories == Approx(165.0));
        REQUIRE(foods[0].fiber == Approx(0.0));
    }
    
    SECTION("Add multiple foods") {
        Food food1;
        food1.name = "Avocado";
        food1.carbs = 9.0;
        food1.protein = 2.0;
        food1.fat = 15.0;
        food1.fiber = 7.0;
        
        Food food2;
        food2.name = "Eggs";
        food2.carbs = 1.1;
        food2.protein = 13.0;
        food2.fat = 11.0;
        food2.fiber = 0.0;
        
        REQUIRE(db.addFood(food1));
        REQUIRE(db.addFood(food2));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 2);
        REQUIRE(foods[0].name == "Avocado");
        REQUIRE(foods[1].name == "Eggs");
    }
    
    SECTION("Update food") {
        Food food;
        food.name = "Original Name";
        food.carbs = 10.0;
        food.protein = 20.0;
        
        REQUIRE(db.addFood(food));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        
        // Update the food
        Food updatedFood = foods[0];
        updatedFood.name = "Updated Name";
        updatedFood.carbs = 15.0;
        updatedFood.protein = 25.0;
        
        REQUIRE(db.updateFood(updatedFood));
        
        foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        REQUIRE(foods[0].name == "Updated Name");
        REQUIRE(foods[0].carbs == Approx(15.0));
        REQUIRE(foods[0].protein == Approx(25.0));
    }
    
    SECTION("Delete food") {
        Food food;
        food.name = "To Delete";
        
        REQUIRE(db.addFood(food));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        
        int foodId = foods[0].id;
        REQUIRE(db.deleteFood(foodId));
        
        foods = db.getAllFoods();
        REQUIRE(foods.empty());
    }
    
    SECTION("Get food by ID") {
        Food food;
        food.name = "Test Food";
        food.carbs = 5.0;
        food.protein = 10.0;
        food.fat = 8.0;
        
        REQUIRE(db.addFood(food));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        
        int foodId = foods[0].id;
        Food retrieved = db.getFoodById(foodId);
        
        REQUIRE(retrieved.id == foodId);
        REQUIRE(retrieved.name == "Test Food");
        REQUIRE(retrieved.carbs == Approx(5.0));
        REQUIRE(retrieved.protein == Approx(10.0));
        REQUIRE(retrieved.fat == Approx(8.0));
    }
    
    SECTION("Get non-existent food returns empty Food") {
        Food food = db.getFoodById(99999);
        REQUIRE(food.id == 0);
        REQUIRE(food.name.empty());
    }
}

TEST_CASE("Database - Meal CRUD Operations", "[database][meal]") {
    TestDatabase testDb;
    Database& db = testDb.get();
    
    // Setup: Add foods first
    Food broccoli;
    broccoli.name = "Broccoli";
    broccoli.quantity = 100.0;
    broccoli.unit = "g";
    broccoli.carbs = 7.0;
    broccoli.fiber = 2.5;
    broccoli.protein = 3.0;
    broccoli.fat = 0.5;
    broccoli.calories = 35.0;
    
    Food chicken;
    chicken.name = "Chicken";
    chicken.quantity = 100.0;
    chicken.unit = "g";
    chicken.carbs = 0.0;
    chicken.fiber = 0.0;
    chicken.protein = 31.0;
    chicken.fat = 3.6;
    chicken.calories = 165.0;
    
    REQUIRE(db.addFood(broccoli));
    REQUIRE(db.addFood(chicken));
    
    auto foods = db.getAllFoods();
    REQUIRE(foods.size() == 2);
    
    broccoli = foods[0];
    chicken = foods[1];
    
    SECTION("Add and retrieve a meal") {
        Meal meal;
        meal.name = "Breakfast";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(broccoli, 100.0, 1.0);
        meal.foods.emplace_back(chicken, 150.0, 1.5);
        
        REQUIRE(db.addMeal(meal));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 1);
        REQUIRE(meals[0].name == "Breakfast");
        REQUIRE(meals[0].date == "2025-12-04");
        REQUIRE(meals[0].foods.size() == 2);
        
        // Verify net carbs calculation
        double expectedNetCarbs = (7.0 - 2.5) * 1.0;  // broccoli: 100g
        REQUIRE(meals[0].getNetCarbs() == Approx(expectedNetCarbs).epsilon(0.01));
    }
    
    SECTION("Add multiple meals on same date") {
        Meal breakfast;
        breakfast.name = "Breakfast";
        breakfast.date = "2025-12-04";
        breakfast.foods.emplace_back(chicken, 100.0, 1.0);
        
        Meal lunch;
        lunch.name = "Lunch";
        lunch.date = "2025-12-04";
        lunch.foods.emplace_back(broccoli, 200.0, 2.0);
        
        REQUIRE(db.addMeal(breakfast));
        REQUIRE(db.addMeal(lunch));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 2);
    }
    
    SECTION("Get meals from different dates") {
        Meal meal1;
        meal1.name = "Day 1 Meal";
        meal1.date = "2025-12-04";
        meal1.foods.emplace_back(chicken, 100.0, 1.0);
        
        Meal meal2;
        meal2.name = "Day 2 Meal";
        meal2.date = "2025-12-05";
        meal2.foods.emplace_back(broccoli, 100.0, 1.0);
        
        REQUIRE(db.addMeal(meal1));
        REQUIRE(db.addMeal(meal2));
        
        auto meals1 = db.getMealsByDate("2025-12-04");
        auto meals2 = db.getMealsByDate("2025-12-05");
        
        REQUIRE(meals1.size() == 1);
        REQUIRE(meals2.size() == 1);
        REQUIRE(meals1[0].name == "Day 1 Meal");
        REQUIRE(meals2[0].name == "Day 2 Meal");
    }
    
    SECTION("Update meal") {
        Meal meal;
        meal.name = "Original Meal";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(chicken, 100.0, 1.0);
        
        REQUIRE(db.addMeal(meal));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 1);
        
        Meal updatedMeal = meals[0];
        updatedMeal.name = "Updated Meal";
        updatedMeal.date = "2025-12-05";
        updatedMeal.foods.clear();
        updatedMeal.foods.emplace_back(broccoli, 200.0, 2.0);
        
        REQUIRE(db.updateMeal(updatedMeal));
        
        auto oldDateMeals = db.getMealsByDate("2025-12-04");
        auto newDateMeals = db.getMealsByDate("2025-12-05");
        
        REQUIRE(oldDateMeals.empty());
        REQUIRE(newDateMeals.size() == 1);
        REQUIRE(newDateMeals[0].name == "Updated Meal");
        REQUIRE(newDateMeals[0].foods.size() == 1);
    }
    
    SECTION("Delete meal") {
        Meal meal;
        meal.name = "To Delete";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(chicken, 100.0, 1.0);
        
        REQUIRE(db.addMeal(meal));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 1);
        
        int mealId = meals[0].id;
        REQUIRE(db.deleteMeal(mealId));
        
        meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.empty());
    }
    
    SECTION("Get meal by ID") {
        Meal meal;
        meal.name = "Test Meal";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(chicken, 100.0, 1.0);
        meal.foods.emplace_back(broccoli, 100.0, 1.0);
        
        REQUIRE(db.addMeal(meal));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 1);
        
        int mealId = meals[0].id;
        Meal retrieved = db.getMealById(mealId);
        
        REQUIRE(retrieved.id == mealId);
        REQUIRE(retrieved.name == "Test Meal");
        REQUIRE(retrieved.date == "2025-12-04");
        REQUIRE(retrieved.foods.size() == 2);
    }
    
    SECTION("Get non-existent meal returns empty Meal") {
        Meal meal = db.getMealById(99999);
        REQUIRE(meal.id == 0);
        REQUIRE(meal.name.empty());
        REQUIRE(meal.foods.empty());
    }
}

TEST_CASE("Database - Edge Cases", "[database][edge]") {
    TestDatabase testDb;
    Database& db = testDb.get();
    
    SECTION("Food with special characters in name") {
        Food food;
        food.name = "Food's \"Special\" Name";
        food.carbs = 5.0;
        
        REQUIRE(db.addFood(food));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        // Note: This might fail due to SQL injection vulnerability
        // but we test the current behavior
    }
    
    SECTION("Meal with no foods") {
        Meal meal;
        meal.name = "Empty Meal";
        meal.date = "2025-12-04";
        // No foods added
        
        REQUIRE(db.addMeal(meal));
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.size() == 1);
        REQUIRE(meals[0].foods.empty());
        REQUIRE(meals[0].getNetCarbs() == Approx(0.0));
        REQUIRE(meals[0].getTotalProtein() == Approx(0.0));
    }
    
    SECTION("Food with zero values") {
        Food water;
        water.name = "Water";
        water.carbs = 0.0;
        water.protein = 0.0;
        water.fat = 0.0;
        water.calories = 0.0;
        water.fiber = 0.0;
        
        REQUIRE(db.addFood(water));
        
        auto foods = db.getAllFoods();
        REQUIRE(foods.size() == 1);
        REQUIRE(foods[0].getTotalMacros() == Approx(0.0));
    }
    
    SECTION("Query empty database") {
        auto foods = db.getAllFoods();
        REQUIRE(foods.empty());
        
        auto meals = db.getMealsByDate("2025-12-04");
        REQUIRE(meals.empty());
    }
}
