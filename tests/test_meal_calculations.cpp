/**
 * Meal Struct Calculation Tests
 * 
 * Tests for Meal struct calculation methods including net carbs, totals, etc.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "database.h"

using Catch::Approx;

TEST_CASE("Meal - Net Carbs Calculation", "[meal][net_carbs]") {
    
    SECTION("Single food with fiber") {
        Food broccoli;
        broccoli.carbs = 7.0;
        broccoli.fiber = 2.5;
        broccoli.protein = 3.0;
        broccoli.fat = 0.5;
        
        Meal meal;
        meal.name = "Lunch";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(broccoli, 100.0, 1.0);
        
        // Net carbs = (7.0 - 2.5) * (100.0 / 100.0) = 4.5g
        REQUIRE(meal.getNetCarbs() == Approx(4.5));
    }
    
    SECTION("Multiple foods with varying fiber") {
        Food broccoli;
        broccoli.carbs = 7.0;
        broccoli.fiber = 2.5;
        
        Food avocado;
        avocado.carbs = 9.0;
        avocado.fiber = 7.0;
        
        Meal meal;
        meal.name = "Meal";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(broccoli, 100.0, 1.0);
        meal.foods.emplace_back(avocado, 100.0, 1.0);
        
        // Net carbs = (7.0 - 2.5) + (9.0 - 7.0) = 4.5 + 2.0 = 6.5g
        REQUIRE(meal.getNetCarbs() == Approx(6.5));
    }
    
    SECTION("Food with no fiber") {
        Food chicken;
        chicken.carbs = 0.0;
        chicken.fiber = 0.0;
        chicken.protein = 31.0;
        
        Meal meal;
        meal.name = "Dinner";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(chicken, 150.0, 1.5);
        
        REQUIRE(meal.getNetCarbs() == Approx(0.0));
    }
    
    SECTION("Food with more fiber than carbs") {
        Food food;
        food.carbs = 5.0;
        food.fiber = 10.0;  // More fiber than carbs
        
        Meal meal;
        meal.name = "Test";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(food, 100.0, 1.0);
        
        // Should return 0, not negative
        REQUIRE(meal.getNetCarbs() == Approx(0.0));
    }
    
    SECTION("Scaled quantities") {
        Food food;
        food.carbs = 10.0;
        food.fiber = 2.0;
        
        Meal meal;
        meal.name = "Snack";
        meal.date = "2025-12-04";
        meal.foods.emplace_back(food, 50.0, 0.5);  // Half serving
        
        // Net carbs = (10.0 - 2.0) * (50.0 / 100.0) = 8.0 * 0.5 = 4.0g
        REQUIRE(meal.getNetCarbs() == Approx(4.0));
    }
    
    SECTION("Empty meal") {
        Meal meal;
        meal.name = "Empty";
        meal.date = "2025-12-04";
        
        REQUIRE(meal.getNetCarbs() == Approx(0.0));
    }
}

TEST_CASE("Meal - Total Carbs Calculation", "[meal][carbs]") {
    
    SECTION("Single food") {
        Food food;
        food.carbs = 10.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 100.0, 1.0);
        
        REQUIRE(meal.getTotalCarbs() == Approx(10.0));
    }
    
    SECTION("Multiple foods") {
        Food food1;
        food1.carbs = 10.0;
        
        Food food2;
        food2.carbs = 5.0;
        
        Meal meal;
        meal.foods.emplace_back(food1, 100.0, 1.0);
        meal.foods.emplace_back(food2, 100.0, 1.0);
        
        REQUIRE(meal.getTotalCarbs() == Approx(15.0));
    }
    
    SECTION("Scaled quantities") {
        Food food;
        food.carbs = 20.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 50.0, 0.5);  // Half serving
        
        REQUIRE(meal.getTotalCarbs() == Approx(10.0));
    }
}

TEST_CASE("Meal - Total Protein Calculation", "[meal][protein]") {
    
    SECTION("Single food") {
        Food chicken;
        chicken.protein = 31.0;
        
        Meal meal;
        meal.foods.emplace_back(chicken, 100.0, 1.0);
        
        REQUIRE(meal.getTotalProtein() == Approx(31.0));
    }
    
    SECTION("Multiple foods") {
        Food chicken;
        chicken.protein = 31.0;
        
        Food broccoli;
        broccoli.protein = 3.0;
        
        Meal meal;
        meal.foods.emplace_back(chicken, 100.0, 1.0);
        meal.foods.emplace_back(broccoli, 100.0, 1.0);
        
        REQUIRE(meal.getTotalProtein() == Approx(34.0));
    }
    
    SECTION("Scaled quantities") {
        Food food;
        food.protein = 20.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 200.0, 2.0);  // Double serving
        
        REQUIRE(meal.getTotalProtein() == Approx(40.0));
    }
}

TEST_CASE("Meal - Total Fat Calculation", "[meal][fat]") {
    
    SECTION("Single food") {
        Food avocado;
        avocado.fat = 15.0;
        
        Meal meal;
        meal.foods.emplace_back(avocado, 100.0, 1.0);
        
        REQUIRE(meal.getTotalFat() == Approx(15.0));
    }
    
    SECTION("Multiple foods") {
        Food avocado;
        avocado.fat = 15.0;
        
        Food olive_oil;
        olive_oil.fat = 14.0;
        
        Meal meal;
        meal.foods.emplace_back(avocado, 100.0, 1.0);
        meal.foods.emplace_back(olive_oil, 100.0, 1.0);
        
        REQUIRE(meal.getTotalFat() == Approx(29.0));
    }
}

TEST_CASE("Meal - Total Calories Calculation", "[meal][calories]") {
    
    SECTION("Single food") {
        Food food;
        food.calories = 165.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 100.0, 1.0);
        
        REQUIRE(meal.getTotalCalories() == Approx(165.0));
    }
    
    SECTION("Multiple foods") {
        Food food1;
        food1.calories = 165.0;
        
        Food food2;
        food2.calories = 35.0;
        
        Meal meal;
        meal.foods.emplace_back(food1, 100.0, 1.0);
        meal.foods.emplace_back(food2, 100.0, 1.0);
        
        REQUIRE(meal.getTotalCalories() == Approx(200.0));
    }
    
    SECTION("Scaled quantities") {
        Food food;
        food.calories = 100.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 150.0, 1.5);  // 1.5x serving
        
        REQUIRE(meal.getTotalCalories() == Approx(150.0));
    }
}

TEST_CASE("Meal - Real World Examples", "[meal][realistic]") {
    
    SECTION("Keto breakfast: eggs and avocado") {
        Food eggs;
        eggs.carbs = 1.1;
        eggs.fiber = 0.0;
        eggs.protein = 13.0;
        eggs.fat = 11.0;
        eggs.calories = 155.0;
        
        Food avocado;
        avocado.carbs = 9.0;
        avocado.fiber = 7.0;
        avocado.protein = 2.0;
        avocado.fat = 15.0;
        avocado.calories = 160.0;
        
        Meal breakfast;
        breakfast.name = "Breakfast";
        breakfast.date = "2025-12-04";
        breakfast.foods.emplace_back(eggs, 100.0, 2.0);      // 2 eggs (100g)
        breakfast.foods.emplace_back(avocado, 100.0, 1.0);   // 100g avocado
        
        REQUIRE(breakfast.getNetCarbs() == Approx(3.1));  // 1.1 + (9.0 - 7.0)
        REQUIRE(breakfast.getTotalProtein() == Approx(15.0));  // 13.0 + 2.0
        REQUIRE(breakfast.getTotalFat() == Approx(26.0));  // 11.0 + 15.0
        REQUIRE(breakfast.getTotalCalories() == Approx(315.0));  // 155.0 + 160.0
    }
    
    SECTION("Keto lunch: chicken and broccoli") {
        Food chicken;
        chicken.carbs = 0.0;
        chicken.fiber = 0.0;
        chicken.protein = 31.0;
        chicken.fat = 3.6;
        chicken.calories = 165.0;
        
        Food broccoli;
        broccoli.carbs = 7.0;
        broccoli.fiber = 2.5;
        broccoli.protein = 3.0;
        broccoli.fat = 0.5;
        broccoli.calories = 35.0;
        
        Meal lunch;
        lunch.name = "Lunch";
        lunch.date = "2025-12-04";
        lunch.foods.emplace_back(chicken, 150.0, 1.5);  // 150g chicken
        lunch.foods.emplace_back(broccoli, 200.0, 2.0); // 200g broccoli
        
        REQUIRE(lunch.getNetCarbs() == Approx(9.0));  // (7.0 - 2.5) * 2
        REQUIRE(lunch.getTotalProtein() == Approx(52.5));  // 31.0 * 1.5 + 3.0 * 2
        REQUIRE(lunch.getTotalFat() == Approx(6.4));  // 3.6 * 1.5 + 0.5 * 2
    }
    
    SECTION("High fat snack: macadamia nuts") {
        Food macadamia;
        macadamia.quantity = 28.0;  // 1oz
        macadamia.carbs = 4.0;
        macadamia.fiber = 2.5;
        macadamia.protein = 2.0;
        macadamia.fat = 21.0;
        macadamia.calories = 204.0;
        
        Meal snack;
        snack.name = "Snack";
        snack.date = "2025-12-04";
        snack.foods.emplace_back(macadamia, 100.0, 1.0);
        
        REQUIRE(snack.getNetCarbs() == Approx(1.5));  // 4.0 - 2.5
        REQUIRE(snack.getTotalProtein() == Approx(2.0));
        REQUIRE(snack.getTotalFat() == Approx(21.0));
    }
}

TEST_CASE("Meal - Default Values", "[meal][defaults]") {
    
    SECTION("Meal with default constructor") {
        Meal meal;
        
        REQUIRE(meal.id == 0);
        REQUIRE(meal.name.empty());
        REQUIRE(meal.date.empty());
        REQUIRE(meal.foods.empty());
        REQUIRE(meal.getNetCarbs() == Approx(0.0));
        REQUIRE(meal.getTotalCarbs() == Approx(0.0));
        REQUIRE(meal.getTotalProtein() == Approx(0.0));
        REQUIRE(meal.getTotalFat() == Approx(0.0));
        REQUIRE(meal.getTotalCalories() == Approx(0.0));
    }
}

TEST_CASE("Meal - Edge Cases", "[meal][edge]") {
    
    SECTION("Meal with zero quantity foods") {
        Food food;
        food.carbs = 10.0;
        food.protein = 20.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 0.0, 0.0);
        
        REQUIRE(meal.getTotalCarbs() == Approx(0.0));
        REQUIRE(meal.getTotalProtein() == Approx(0.0));
    }
    
    SECTION("Meal with very small quantities") {
        Food food;
        food.carbs = 10.0;
        food.protein = 20.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 1.0, 0.01);
        
        REQUIRE(meal.getTotalCarbs() == Approx(0.1));
        REQUIRE(meal.getTotalProtein() == Approx(0.2));
    }
    
    SECTION("Meal with large quantities") {
        Food food;
        food.carbs = 10.0;
        food.protein = 20.0;
        
        Meal meal;
        meal.foods.emplace_back(food, 1000.0, 10.0);
        
        REQUIRE(meal.getTotalCarbs() == Approx(100.0));
        REQUIRE(meal.getTotalProtein() == Approx(200.0));
    }
}
