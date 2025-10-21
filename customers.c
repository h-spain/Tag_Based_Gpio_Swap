#include "customers.h"
#include <string.h>

// Define and initialize the customer database with UID, name, and role
Customer customers[MAX_CUSTOMERS] = {
    {"E0040100A42732A6", "User A", "admin"},
    {"04721D923E6480", "User B", "user"},
    {"0114AB2DDC", "User C", "user"},
    {"7EE53822", "User D", "user"},
    {"E5380BAD", "User E", "user"},
    {"042D8E32F83280", "User F", "user"},
    {"A3E32306", "User G", "user"},
    {"823F1D00FBFF12E0", "User H", "user"},
    {"04DAA28A8E2680", "User I", "user"},
    {"B2242B6F", "User J", "user"}
};

// Search for a customer by UID in the customer array
int findCustomerByUID(Customer customers[], int count, const char* uid) {
    // Loop through each customer in the array
    for (int i = 0; i < count; i++) {  
        // Compare the current customer's UID with the scanned UID
        if (strcmp(customers[i].uid, uid) == 0) {        
            // If a match is found, return the index of the customer
            return i;
        }
    }  
    // If no match is found, return -1
    return -1;
}