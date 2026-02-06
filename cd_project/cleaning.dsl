// d:\cd_project\cleaning.dsl
// My Data Cleaning Script for 'input.csv'

// Phase 1: Load data and initial inspection
LOAD "input.csv";
PRINT HEAD 3;

// Phase 2: Handle missing values
FILLNA "Price" WITH MEAN;
FILLNA "Comments" WITH "No Comment";
DROPNA IN "ProductName"; // Drop rows if the product name is missing

// Phase 3: Data transformation
CHANGE_TYPE "Stock" TO "integer"; // Convert Stock to integer type
CHANGE_TYPE "Price" TO "float";   // Convert Price to float type
REPLACE "extra stock" WITH "Surplus" IN "Comments";
RENAME "Comments" TO "Notes"; // Make the column name more descriptive

// Phase 4: String cleaning
TRIM "ProductName"; // Remove leading/trailing whitespace from product names
TO_LOWERCASE "Category"; // Standardize category names to lowercase

// Phase 5: Filter out irrelevant data
FILTER "Stock" > 0; // Keep only products that are in stock

// Phase 6: Deduplicate and finalize structure
DROP "ProductID";
DEDUPLICATE ON "ProductName", "Category"; // Remove duplicates based on product name and category

// Phase 7: Final selection and ordering
SELECT "ProductName", "Category", "Price", "Stock", "Notes";
SORT BY "Price" DESC; // Sort by price, most expensive first
SHOW SUMMARY;

// Phase 8: Save the result
SAVE "cleaned_data.csv";

// Final output
PRINT HEAD 10;
