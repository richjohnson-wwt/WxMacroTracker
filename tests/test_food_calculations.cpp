/**
 * Food Struct Calculation Tests
 * 
 * Tests for Food struct helper methods and calculations.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "database.h"

using Catch::Approx;

TEST_CASE("Food - Total Macros Calculation", "[food][calculations]") {
    
    SECTION("Total macros with all values") {
        Food food;
        food.carbs = 10.0;
        food.protein = 20.0;
        food.fat = 15.0;
        
        REQUIRE(food.getTotalMacros() == Approx(45.0));
    }
    
    SECTION("Total macros with zero values") {
        Food food;
        food.carbs = 0.0;
        food.protein = 0.0;
        food.fat = 0.0;
        
        REQUIRE(food.getTotalMacros() == Approx(0.0));
    }
    
    SECTION("Total macros with only one macro") {
        Food food;
        food.carbs = 0.0;
        food.protein = 25.0;
        food.fat = 0.0;
        
        REQUIRE(food.getTotalMacros() == Approx(25.0));
    }
    
    SECTION("Total macros with decimal values") {
        Food food;
        food.carbs = 5.5;
        food.protein = 12.3;
        food.fat = 8.7;
        
        REQUIRE(food.getTotalMacros() == Approx(26.5));
    }
}

TEST_CASE("Food - Per 100g Conversions", "[food][calculations][conversions]") {
    
    SECTION("Conversion from 100g serving size") {
        Food food;
        food.quantity = 100.0;
        food.carbs = 10.0;
        food.protein = 20.0;
        food.fat = 15.0;
        food.calories = 250.0;
        food.fiber = 2.0;
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
        REQUIRE(food.getFatPer100g() == Approx(15.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(250.0));
        REQUIRE(food.getFiberPer100g() == Approx(2.0));
    }
    
    SECTION("Conversion from 50g serving size") {
        Food food;
        food.quantity = 50.0;
        food.carbs = 5.0;      // 5g per 50g serving
        food.protein = 10.0;    // 10g per 50g serving
        food.fat = 7.5;         // 7.5g per 50g serving
        food.calories = 125.0;  // 125 cal per 50g serving
        food.fiber = 1.0;       // 1g per 50g serving
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
        REQUIRE(food.getFatPer100g() == Approx(15.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(250.0));
        REQUIRE(food.getFiberPer100g() == Approx(2.0));
    }
    
    SECTION("Conversion from 200g serving size") {
        Food food;
        food.quantity = 200.0;
        food.carbs = 20.0;      // 20g per 200g serving
        food.protein = 40.0;    // 40g per 200g serving
        food.fat = 30.0;        // 30g per 200g serving
        food.calories = 500.0;  // 500 cal per 200g serving
        food.fiber = 4.0;       // 4g per 200g serving
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
        REQUIRE(food.getFatPer100g() == Approx(15.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(250.0));
        REQUIRE(food.getFiberPer100g() == Approx(2.0));
    }
    
    SECTION("Conversion from 1g serving size") {
        Food food;
        food.quantity = 1.0;
        food.carbs = 0.1;       // 0.1g per 1g serving
        food.protein = 0.2;     // 0.2g per 1g serving
        food.fat = 0.15;        // 0.15g per 1g serving
        food.calories = 2.5;    // 2.5 cal per 1g serving
        food.fiber = 0.02;      // 0.02g per 1g serving
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
        REQUIRE(food.getFatPer100g() == Approx(15.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(250.0));
        REQUIRE(food.getFiberPer100g() == Approx(2.0));
    }
    
    SECTION("Conversion with zero values") {
        Food food;
        food.quantity = 100.0;
        food.carbs = 0.0;
        food.protein = 0.0;
        food.fat = 0.0;
        food.calories = 0.0;
        food.fiber = 0.0;
        
        REQUIRE(food.getCarbsPer100g() == Approx(0.0));
        REQUIRE(food.getProteinPer100g() == Approx(0.0));
        REQUIRE(food.getFatPer100g() == Approx(0.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(0.0));
        REQUIRE(food.getFiberPer100g() == Approx(0.0));
    }
    
    SECTION("Conversion from 28g serving size (1oz)") {
        Food food;
        food.quantity = 28.0;
        food.unit = "oz";
        food.carbs = 2.8;       // 2.8g per 28g serving
        food.protein = 5.6;     // 5.6g per 28g serving
        food.fat = 4.2;         // 4.2g per 28g serving
        food.calories = 70.0;   // 70 cal per 28g serving
        food.fiber = 0.56;      // 0.56g per 28g serving
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
        REQUIRE(food.getFatPer100g() == Approx(15.0));
        REQUIRE(food.getCaloriesPer100g() == Approx(250.0));
        REQUIRE(food.getFiberPer100g() == Approx(2.0));
    }
}

TEST_CASE("Food - Default Values", "[food][defaults]") {
    
    SECTION("Food with default constructor") {
        Food food;
        
        REQUIRE(food.id == 0);
        REQUIRE(food.name.empty());
        REQUIRE(food.quantity == Approx(100.0));
        REQUIRE(food.unit == "g");
        REQUIRE(food.carbs == Approx(0.0));
        REQUIRE(food.protein == Approx(0.0));
        REQUIRE(food.fat == Approx(0.0));
        REQUIRE(food.calories == Approx(0.0));
        REQUIRE(food.fiber == Approx(0.0));
    }
}

TEST_CASE("Food - Real World Examples", "[food][realistic]") {
    
    SECTION("Chicken Breast (high protein, low fat)") {
        Food chicken;
        chicken.name = "Chicken Breast";
        chicken.quantity = 100.0;
        chicken.unit = "g";
        chicken.carbs = 0.0;
        chicken.fiber = 0.0;
        chicken.protein = 31.0;
        chicken.fat = 3.6;
        chicken.calories = 165.0;
        
        REQUIRE(chicken.getTotalMacros() == Approx(34.6));
        REQUIRE(chicken.getProteinPer100g() == Approx(31.0));
        REQUIRE(chicken.getFatPer100g() == Approx(3.6));
    }
    
    SECTION("Avocado (high fat, high fiber)") {
        Food avocado;
        avocado.name = "Avocado";
        avocado.quantity = 100.0;
        avocado.unit = "g";
        avocado.carbs = 9.0;
        avocado.fiber = 7.0;
        avocado.protein = 2.0;
        avocado.fat = 15.0;
        avocado.calories = 160.0;
        
        REQUIRE(avocado.getTotalMacros() == Approx(26.0));
        // Net carbs would be 9.0 - 7.0 = 2.0 (calculated in Meal)
    }
    
    SECTION("Broccoli (low calorie, high fiber)") {
        Food broccoli;
        broccoli.name = "Broccoli";
        broccoli.quantity = 100.0;
        broccoli.unit = "g";
        broccoli.carbs = 7.0;
        broccoli.fiber = 2.5;
        broccoli.protein = 3.0;
        broccoli.fat = 0.5;
        broccoli.calories = 35.0;
        
        REQUIRE(broccoli.getTotalMacros() == Approx(10.5));
        REQUIRE(broccoli.getFiberPer100g() == Approx(2.5));
    }
    
    SECTION("Heavy Cream (high fat, minimal carbs)") {
        Food cream;
        cream.name = "Heavy Cream";
        cream.quantity = 15.0;  // 1 tablespoon
        cream.unit = "tbsp";
        cream.carbs = 0.4;
        cream.fiber = 0.0;
        cream.protein = 0.3;
        cream.fat = 5.5;
        cream.calories = 51.0;
        
        REQUIRE(cream.getTotalMacros() == Approx(6.2));
        // Per 100g calculations
        REQUIRE(cream.getCarbsPer100g() == Approx(2.667).epsilon(0.01));
        REQUIRE(cream.getFatPer100g() == Approx(36.667).epsilon(0.01));
    }
    
    SECTION("Almonds (balanced macros)") {
        Food almonds;
        almonds.name = "Almonds";
        almonds.quantity = 28.0;  // 1 oz
        almonds.unit = "oz";
        almonds.carbs = 6.0;
        almonds.fiber = 3.5;
        almonds.protein = 6.0;
        almonds.fat = 14.0;
        almonds.calories = 164.0;
        
        REQUIRE(almonds.getTotalMacros() == Approx(26.0));
        // Per 100g
        REQUIRE(almonds.getProteinPer100g() == Approx(21.429).epsilon(0.01));
        REQUIRE(almonds.getFatPer100g() == Approx(50.0));
    }
}

TEST_CASE("Food - Edge Cases", "[food][edge]") {
    
    SECTION("Very small serving size") {
        Food food;
        food.quantity = 0.1;
        food.carbs = 0.01;
        food.protein = 0.02;
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
    }
    
    SECTION("Very large serving size") {
        Food food;
        food.quantity = 1000.0;
        food.carbs = 100.0;
        food.protein = 200.0;
        
        REQUIRE(food.getCarbsPer100g() == Approx(10.0));
        REQUIRE(food.getProteinPer100g() == Approx(20.0));
    }
    
    SECTION("Food with high fiber (more fiber than carbs edge case)") {
        Food food;
        food.carbs = 5.0;
        food.fiber = 10.0;  // More fiber than carbs (unusual but possible in supplements)
        food.protein = 2.0;
        
        REQUIRE(food.getTotalMacros() == Approx(7.0));
        // Note: Meal::getNetCarbs() should handle this by returning max(0, carbs - fiber)
    }
}
