-- MyWxMacros Database Initialization
-- Keto-friendly foods with nutritional data per 100g

-- Create tables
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

CREATE TABLE IF NOT EXISTS meals (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    date TEXT NOT NULL,
    name TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS meal_foods (
    meal_id INTEGER,
    food_id INTEGER,
    quantity REAL NOT NULL,
    serving_size REAL NOT NULL DEFAULT 1.0,
    FOREIGN KEY (meal_id) REFERENCES meals(id),
    FOREIGN KEY (food_id) REFERENCES foods(id),
    PRIMARY KEY (meal_id, food_id)
);

-- Insert keto-friendly foods with serving size and nutritional data per serving
-- Format: INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES (...)

-- Dairy & Creams (common serving sizes)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Heavy Cream', 15.0, 'mL', 0.5, 0.3, 5.4, 52.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Butter', 1, 'tbsp', 0.0, 0.1, 12, 100.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Sour Cream', 30.0, 'g', 1.2, 0.7, 6.0, 64.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Cream Cheese', 30.0, 'g', 1.2, 1.8, 10.2, 105.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Cheddar Cheese', 30.0, 'g', 0.4, 2.1, 9.9, 121.0, 0.0);

-- Proteins (common serving sizes)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Ground Beef (80% lean)', 100.0, 'g', 0.0, 26.0, 20.0, 254.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Chicken Breast', 100.0, 'g', 0.0, 31.0, 3.6, 165.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Salmon', 100.0, 'g', 0.0, 25.0, 13.0, 208.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Large Egg', 1, 'each', 0.4, 6.5, 5.5, 78.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Bacon', 20.0, 'g', 0.1, 2.4, 8.4, 108.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Tuna (canned in oil)', 50.0, 'g', 0.0, 14.5, 4.0, 93.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Pork Chops', 100.0, 'g', 0.0, 25.0, 14.0, 209.0, 0.0);

-- Oils & Fats (common serving sizes)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('MCT Oil', 15.0, 'mL', 0.0, 0.0, 15.0, 129.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Olive Oil', 15.0, 'mL', 0.0, 0.0, 15.0, 132.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Avocado Oil', 15.0, 'mL', 0.0, 0.0, 15.0, 132.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Coconut Oil', 15.0, 'mL', 0.0, 0.0, 15.0, 129.0, 0.0);

-- Vegetables (common serving sizes)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Avocado', 50.0, 'g', 4.3, 1.0, 7.5, 80.0, 3.4);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Broccoli', 100.0, 'g', 7.0, 2.8, 0.4, 34.0, 2.6);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Spinach', 100.0, 'g', 3.6, 2.9, 0.4, 23.0, 2.2);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Cauliflower', 100.0, 'g', 5.0, 1.9, 0.3, 25.0, 2.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Zucchini', 100.0, 'g', 3.1, 1.4, 0.3, 17.0, 1.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Asparagus', 100.0, 'g', 3.9, 2.2, 0.2, 20.0, 2.1);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Green Beans', 100.0, 'g', 7.0, 1.8, 0.2, 31.0, 3.4);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Cucumber', 100.0, 'g', 3.6, 0.7, 0.1, 15.0, 0.5);

-- Nuts & Seeds (small portion sizes for keto)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Almonds', 20.0, 'g', 4.3, 4.2, 10.0, 116.0, 2.5);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Macadamia Nuts', 20.0, 'g', 2.8, 1.6, 15.2, 144.0, 1.7);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Pecans', 20.0, 'g', 2.8, 1.8, 14.4, 138.0, 1.9);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Chia Seeds', 15.0, 'g', 6.3, 2.5, 4.6, 73.0, 5.2);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Flax Seeds', 15.0, 'g', 4.3, 2.7, 6.3, 80.0, 4.1);

-- Beverages & Miscellaneous
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Coffee (black)', 240.0, 'mL', 0.0, 0.2, 0.0, 2.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Diet Soda', 355.0, 'mL', 0.0, 0.0, 0.0, 0.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Water', 240.0, 'mL', 0.0, 0.0, 0.0, 0.0, 0.0);

-- Sweeteners (minimal serving sizes)
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Erythritol', 5.0, 'g', 5.0, 0.0, 0.0, 20.0, 0.0);
INSERT INTO foods (name, quantity, unit, carbs, protein, fat, calories, fiber) VALUES ('Stevia (pure)', 0.1, 'g', 0.0, 0.0, 0.0, 0.0, 0.0);

-- Sample Meals (for testing)
-- These would be created through the UI, but included for reference
-- INSERT INTO meals (date, name) VALUES ('2025-12-04', 'Sample Breakfast');
-- INSERT INTO meal_foods (meal_id, food_id, quantity, serving_size) VALUES (1, 4, 200.0, 2.0); -- 2 eggs
-- INSERT INTO meal_foods (meal_id, food_id, quantity, serving_size) VALUES (1, 6, 50.0, 0.5); -- 0.5 avocado
