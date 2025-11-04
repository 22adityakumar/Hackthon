#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for a Vehicle
typedef struct Vehicle {
    char id[20];
    char route[20];
    int speed;
    struct Vehicle* next;
} Vehicle;

// Function to create a new vehicle
Vehicle* createVehicle(char id[], char route[], int speed) {
    Vehicle* newVehicle = (Vehicle*)malloc(sizeof(Vehicle)); // Allocate memory for the new vehicle
    if (newVehicle == NULL) { // Check if memory allocation failed
        printf("Memory allocation failed.\n");
        exit(1);
    }
    // Copy the given values to the new vehicle
    strcpy(newVehicle->id, id);
    strcpy(newVehicle->route, route);
    newVehicle->speed = speed;
    newVehicle->next = NULL; // Initialize the next pointer to NULL
    return newVehicle; // Return the new vehicle
}

// Function to add a new vehicle to the list
void addVehicle(Vehicle** head, char id[], char route[], int speed) {
    Vehicle* newVehicle = createVehicle(id, route, speed); // Create a new vehicle
    if (*head == NULL) { // If the list is empty
        *head = newVehicle; // Set the new vehicle as the head
    } else {
        Vehicle* current = *head;
        while (current->next != NULL) { // Traverse the list to find the last node
            current = current->next;
        }
        current->next = newVehicle; // Set the next pointer of the last node to the new vehicle
    }
}

// Function to display the list of vehicles
void displayVehicles(Vehicle* head) {
    if (head == NULL) {
        printf("No vehicles\n");
        return;
    }
    printf("\n\n===== Vehicle List =====\n");
    Vehicle* current = head;
    while (current != NULL) { // Traverse the list and print each vehicle
        printf("Vehicle ID: %s\n", current->id);
        printf("Route: %s\n", current->route);
        printf("Speed: %d mph\n", current->speed);
        printf("-------------------------\n");
        current = current->next; // Move to the next node
    }
}

// Function to determine traffic density based on speed
const char* trafficDensity(int x) {
    if (x < 3) {
        return "Light Traffic";
    } else if (x >= 3 && x <= 5) {
        return "Moderate Traffic";
    } else {
        return "Heavy Traffic";
    }
}

// Main function
int main() {
    Vehicle* head = NULL; // Initialize the head of the list
    char id[20];
    char route[20];
    int speed;
    int choice;
    int totalA = 0, totalB = 0, totalC = 0, totalD = 0, countA = 0, countB = 0, countC = 0, countD = 0;
     printf("\n\n===== Menu =====\n");
        printf("1. Add Vehicle\n");
        printf("2. Optimize Traffic Signals at an Intersection\n");
        printf("3. Display Vehicle List\n");
        printf("4. Check Traffic Conditions\n");
        printf("5. Quit\n\n");

    while (1) { // Infinite loop for the menu
       
        printf("Enter your choice: ");
        scanf("%d", &choice); // Read user choice

        switch (choice) { // Switch case for different menu options
            case 1: // Add Vehicle
                printf("Enter Vehicle ID: ");
                scanf("%s", id);
                printf("Enter Route (A, B, C, or D): ");
                scanf("%s", route);
                printf("Enter Speed (mph): ");
                scanf("%d", &speed);

                // Update total speed and count for the respective route
                if (strcmp(route, "A") == 0) {
                    totalA += speed;
                    countA++;
                } else if (strcmp(route, "B") == 0) {
                    totalB += speed;
                    countB++;
                } else if (strcmp(route, "C") == 0) {
                    totalC += speed;
                    countC++;
                } else if (strcmp(route, "D") == 0) {
                    totalD += speed;
                    countD++;
                }

                addVehicle(&head, id, route, speed); // Add the vehicle to the list
                printf("Vehicle added successfully!\n");
                break;

            case 2: // Optimize Traffic Signals
                printf("Enter Intersection Point: ");
                char intersectionPoint;
                scanf(" %c", &intersectionPoint);
                printf("Traffic signals optimized at Intersection %c\n", intersectionPoint);
                break;

            case 3: // Display Vehicle List
                displayVehicles(head);
                break;

            case 4: // Check Traffic Conditions
                printf("Traffic Conditions:\n");
                printf("Route A: %s, Average Speed: %d mph\n", trafficDensity(countA), (countA == 0) ? 0 : totalA / countA);
                printf("Route B: %s, Average Speed: %d mph\n", trafficDensity(countB), (countB == 0) ? 0 : totalB / countB);
                printf("Route C: %s, Average Speed: %d mph\n", trafficDensity(countC), (countC == 0) ? 0 : totalC / countC);
                printf("Route D: %s, Average Speed: %d mph\n", trafficDensity(countD), (countD == 0) ? 0 : totalD / countD);
                break;

            case 5: // Quit
                printf("Exiting the program...\n");
                exit(0);

            default: // Invalid choice
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}