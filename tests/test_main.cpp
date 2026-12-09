/**
 * Main test runner using Catch2
 * 
 * This file provides the main entry point for all tests.
 * Individual test files are organized by module:
 * - test_database.cpp: Database CRUD operations
 * - test_food_calculations.cpp: Food struct calculation methods
 * - test_meal_calculations.cpp: Meal struct calculation methods
 */

#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
