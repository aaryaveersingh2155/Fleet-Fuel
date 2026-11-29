/*
 * FLEET FUEL ANALYZER - SIMPLE VERSION FOR BEGINNERS
 *
 * What it does:
 *   - stores vehicles and trips (using structures)
 *   - finds fuel efficiency = distance / fuel   (km per litre)
 *   - ranks vehicles (bubble sort)
 *   - suggests the best vehicle for a load (efficiency + capacity)
 *   - estimates fuel cost
 *
 * RULE: type names without spaces (Pune, Truck1, Ravi)
 *
 * Compile:  gcc fleet_simple.c -o fleet
 * Run:      ./fleet
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A vehicle: name and how much weight it can carry */
struct Vehicle {
    char name[20];
    float capacity;
};

/* A trip: who drove, where, how far, how much fuel */
struct Trip {
    char vehicle[20];
    char driver[20];
    char start[20];
    char end[20];
    float distance;
    float fuel;
};

/* Pointers: these will point to arrays created with malloc */
struct Vehicle *vehicles;
struct Trip *trips;

int vehicleCount = 0;      /* how many vehicles we have stored */
int tripCount = 0;         /* how many trips we have stored */
int maxVehicles, maxTrips; /* size of the arrays */

float fuelPrice = 100;     /* cost of 1 litre */


/* ---------- Function 1: add a vehicle ---------- */
void addVehicle() {
    if (vehicleCount == maxVehicles) {
        printf("Vehicle list is full!\n");
        return;
    }
    printf("Vehicle name: ");
    scanf("%s", vehicles[vehicleCount].name);
    printf("Capacity in kg: ");
    scanf("%f", &vehicles[vehicleCount].capacity);
    vehicleCount++;
    printf("Vehicle added.\n");
}

/* ---------- Function 2: add a trip ---------- */
void addTrip() {
    if (tripCount == maxTrips) {
        printf("Trip list is full!\n");
        return;
    }
    printf("Vehicle name: ");
    scanf("%s", trips[tripCount].vehicle);
    printf("Driver name: ");
    scanf("%s", trips[tripCount].driver);
    printf("Start point: ");
    scanf("%s", trips[tripCount].start);
    printf("End point: ");
    scanf("%s", trips[tripCount].end);
    printf("Distance (km): ");
    scanf("%f", &trips[tripCount].distance);
    printf("Fuel used (litres): ");
    scanf("%f", &trips[tripCount].fuel);

    if (trips[tripCount].fuel <= 0 || trips[tripCount].distance <= 0) {
        printf("Distance and fuel must be more than 0. Trip not saved.\n");
        return;
    }
    tripCount++;
    printf("Trip added.\n");
}

/* ---------- Function 3: show all trips ---------- */
void showTrips() {
    int i;
    printf("\nVehicle  Driver  From  To  km  Litres  km/L\n");
    for (i = 0; i < tripCount; i++) {
        printf("%s  %s  %s  %s  %.1f  %.1f  %.2f\n",
               trips[i].vehicle, trips[i].driver,
               trips[i].start, trips[i].end,
               trips[i].distance, trips[i].fuel,
               trips[i].distance / trips[i].fuel);
    }
}

/* ---------- Function 4: efficiency of one vehicle ----------
   Adds up all its distance and fuel, then divides.        */
float efficiency(char name[]) {
    float totalKm = 0, totalFuel = 0;
    int i;
    for (i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].vehicle, name) == 0) {   /* same name? */
            totalKm = totalKm + trips[i].distance;
            totalFuel = totalFuel + trips[i].fuel;
        }
    }
    if (totalFuel == 0)
        return 0;
    return totalKm / totalFuel;
}

/* ---------- Function 5: rank vehicles (bubble sort) ---------- */
void rankVehicles() {
    float eff[50];            /* efficiency of each vehicle */
    char names[50][20];       /* names, kept in the same order */
    int i, j;

    for (i = 0; i < vehicleCount; i++) {
        strcpy(names[i], vehicles[i].name);
        eff[i] = efficiency(vehicles[i].name);
    }

    /* Bubble sort: compare neighbours, swap if in wrong order */
    for (i = 0; i < vehicleCount - 1; i++) {
        for (j = 0; j < vehicleCount - 1 - i; j++) {
            if (eff[j] < eff[j + 1]) {
                float t = eff[j];
                eff[j] = eff[j + 1];
                eff[j + 1] = t;

                char tempName[20];
                strcpy(tempName, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tempName);
            }
        }
    }

    printf("\n--- Vehicle Ranking (best first) ---\n");
    for (i = 0; i < vehicleCount; i++)
        printf("%d. %s  %.2f km/L\n", i + 1, names[i], eff[i]);
}

/* ---------- Function 6: average efficiency of a route ---------- */
void routeAverage() {
    char start[20], end[20];
    float km = 0, fuel = 0;
    int i;

    printf("Start point: ");
    scanf("%s", start);
    printf("End point: ");
    scanf("%s", end);

    for (i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].start, start) == 0 &&
            strcmp(trips[i].end, end) == 0) {
            km = km + trips[i].distance;
            fuel = fuel + trips[i].fuel;
        }
    }
    if (fuel == 0)
        printf("No trips found on this route.\n");
    else
        printf("Average: %.2f km/L (%.2f litres per 100 km)\n",
               km / fuel, fuel * 100 / km);
}

/* ---------- Function 7: search trips by driver ---------- */
void searchDriver() {
    char name[20];
    int i, found = 0;
    printf("Driver name: ");
    scanf("%s", name);
    for (i = 0; i < tripCount; i++) {
        if (strcmp(trips[i].driver, name) == 0) {
            printf("%s to %s, %.1f km, %.1f L\n", trips[i].start,
                   trips[i].end, trips[i].distance, trips[i].fuel);
            found = 1;
        }
    }
    if (found == 0)
        printf("No trips found.\n");
}

/* ---------- Function 8: suggest best vehicle ----------
   Choose the vehicle with the highest km/L that can carry the load. */
void suggestVehicle() {
    float load, distance, eff, bestEff = 0;
    int i, best = -1;

    printf("Load to carry (kg): ");
    scanf("%f", &load);
    printf("Distance (km): ");
    scanf("%f", &distance);

    for (i = 0; i < vehicleCount; i++) {
        if (vehicles[i].capacity >= load) {       /* strong enough? */
            eff = efficiency(vehicles[i].name);
            if (eff > bestEff) {
                bestEff = eff;
                best = i;
            }
        }
    }

    if (best == -1) {
        printf("No suitable vehicle found.\n");
    } else {
        float litres = distance / bestEff;
        printf("Best vehicle: %s (%.2f km/L)\n", vehicles[best].name, bestEff);
        printf("Fuel needed: %.2f L\n", litres);
        printf("Estimated cost: %.2f\n", litres * fuelPrice);
    }
}

/* ---------- Function 9: simple cost estimate ---------- */
void estimateCost() {
    float distance, eff;
    printf("Distance (km): ");
    scanf("%f", &distance);
    printf("Efficiency (km/L): ");
    scanf("%f", &eff);
    if (eff <= 0) {
        printf("Efficiency must be more than 0.\n");
        return;
    }
    printf("Cost = %.2f\n", distance / eff * fuelPrice);
}


/* ---------- main: the menu ---------- */
int main() {
    int choice;

    printf("How many vehicles at most? ");
    scanf("%d", &maxVehicles);
    printf("How many trips at most? ");
    scanf("%d", &maxTrips);
    if (maxVehicles > 50) maxVehicles = 50;       /* ranking array limit */

    /* malloc = ask the computer for memory for our arrays */
    vehicles = (struct Vehicle *) malloc(maxVehicles * sizeof(struct Vehicle));
    trips = (struct Trip *) malloc(maxTrips * sizeof(struct Trip));
    if (vehicles == NULL || trips == NULL) {
        printf("Not enough memory.\n");
        return 1;
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1. Add vehicle\n");
        printf("2. Add trip\n");
        printf("3. Show trips\n");
        printf("4. Rank vehicles\n");
        printf("5. Route average\n");
        printf("6. Search by driver\n");
        printf("7. Suggest best vehicle\n");
        printf("8. Estimate cost\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) addVehicle();
        else if (choice == 2) addTrip();
        else if (choice == 3) showTrips();
        else if (choice == 4) rankVehicles();
        else if (choice == 5) routeAverage();
        else if (choice == 6) searchDriver();
        else if (choice == 7) suggestVehicle();
        else if (choice == 8) estimateCost();
    } while (choice != 0);

    free(vehicles);      /* give the memory back */
    free(trips);
    return 0;
}
