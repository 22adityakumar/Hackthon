#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for Vehicle
typedef struct Vehicle {
    char id[20];
    char route[20];
    int speed;
    struct Vehicle* next;
} Vehicle;

// Function to create Vehicle details
Vehicle* createVehicle(char id[], char route[], int speed) {
    Vehicle* newVehicle = (Vehicle*)malloc(sizeof(Vehicle)); // Allocate memory for new Vehicle
    if (newVehicle == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    // Copy the provided details into the new Vehicle
    strcpy(newVehicle->id, id);
    strcpy(newVehicle->route, route);
    newVehicle->speed = speed;
    newVehicle->next = NULL;
    return newVehicle;
}

// Function to add newly created vehicle details
void addVehicle(Vehicle** head, char id[], char route[], int speed) {
    Vehicle* newVehicle = createVehicle(id, route, speed); // Create a new Vehicle
    if (*head == NULL) {
        *head = newVehicle; // If list is empty, set new Vehicle as head
    } else {
        // Traverse to the end of the list and append new Vehicle
        Vehicle* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newVehicle;
    }
}

// Function to display the details of all vehicles
void displayVehicles(Vehicle* head) {
    if(head==NULL){
        printf("No vehicles\n");
        return;
    }
    // Traverse through the list and print details of each Vehicle
    Vehicle* current = head;
    while (current != NULL) {
        printf("Vehicle %s added to Route %s with a speed of %d mph.\n", current->id, current->route, current->speed);
        current = current->next;
    }
}

// Function to determine traffic density based on number of vehicles
const char* traffic_density(int x){
    if(x<2){
        return "Light Traffic";
    }
    else if(x>=2 && x<=4){
        return "Moderate Traffic";
    }
    else if(x>4){
        return "Heavy Traffic";
    }
}

int main() {
    Vehicle* head = NULL; // Initialize head pointer to NULL
    char id[20];
    char route[20];
    int speed;
    int choice;
    int total_A = 0, total_B = 0, total_C = 0, total_D = 0, c_A=0, c_B=0, c_C=0, c_D=0, avg_A = 1, avg_B = 1, avg_C = 1, avg_D = 1;
	printf("1. Click 1: to add data of the vehicle\n2. Click 2: to add an intersection for traffic\n3. Display the vehicle additions\n4. Click 4: Traffic Condition \n5. Click 5: To Quit");	

    while(1){
        scanf("%d", &choice); // Take user input for choice
        if(choice==1){ // Add vehicle details
            printf("Enter Vehicle ID: ");
            scanf("%s", id);
            printf("Enter Route: ");
            scanf("%s", route);
            printf("Enter Speed (mph): ");
            scanf("%d", &speed);
            
            // Update total speed and count for respective routes
            if(strcmp(route, "A") == 0){
                total_A += speed; 
                c_A++;
            }
            else if(strcmp(route, "B") == 0){
                total_B += speed; 
                c_B++;
            }
            else if(strcmp(route, "C") == 0){
                total_C += speed; 
                c_C++;
            }
            else if(strcmp(route, "D") == 0){
                total_D += speed; 
                c_D++;
            }
            
            addVehicle(&head, id, route, speed); // Add vehicle to the list
        }
        else if(choice==2){ // Optimize traffic signals at intersection
        	printf("Optimize Traffic Signals at Intersection: \n");
        	char intersection_point;
        	scanf("%s", &intersection_point);
        	printf("Traffic signals optimized at %c\n", intersection_point);
        }
        else if(choice==3){ // Display all vehicle additions
            displayVehicles(head);
        }
        else if(choice==4){ // Display traffic conditions
            // Calculate average speed for each route
            avg_A = total_A / c_A;
            avg_B = total_B / c_B;
            avg_C = total_C / c_C;
            avg_D = total_D / c_D;
            
            // Determine traffic density for each route
            const char *d_A = traffic_density(c_A);
            const char *d_B = traffic_density(c_B);
            const char *d_C = traffic_density(c_C);
            const char *d_D = traffic_density(c_D);
            
            // Print traffic conditions for each route
            printf("Route A: %s, Average Speed: %d mph\n", d_A, avg_A);
            printf("Route B: %s, Average Speed: %d mph\n", d_B, avg_B);
            printf("Route C: %s, Average Speed: %d mph\n", d_C, avg_C);
            printf("Route D: %s, Average Speed: %d mph\n", d_D, avg_D);
        }
        else if(choice==5){ // Quit the program
            break;
        }
    }
}
