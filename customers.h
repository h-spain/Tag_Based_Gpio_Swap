#ifndef CUSTOMERS_H
#define CUSTOMERS_H

// Define the maximum number of customers that can be stored
#define MAX_CUSTOMERS 10
// Define the structure to hold customer information
typedef struct {
    const char* uid;   // Unique identifier for the card/tag
    const char* name;  // Name of the customer
    const char* role;  // Role of the customer (e.g., "admin", "user")
} Customer;
// Declare the global array of customers
extern Customer customers[MAX_CUSTOMERS];
// Declare the function to search for a customer by UID
int findCustomerByUID(Customer customers[], int count, const char* uid);

#endif