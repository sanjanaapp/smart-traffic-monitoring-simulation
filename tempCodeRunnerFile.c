#include <stdio.h>
#include <unistd.h> // for sleep()

#define ROADS 4

// Function to find road with highest traffic
int findMax(int traffic[]) {
    int max = traffic[0];
    int index = 0;

    for(int i = 1; i < ROADS; i++) {
        if(traffic[i] > max) {
            max = traffic[i];
            index = i;
        }
    }

    return index;
}

// Function to display signals
void displaySignals(int greenRoad, int greenTime) {
    printf("\n--- Traffic Signals ---\n");

    for(int i = 0; i < ROADS; i++) {
        if(i == greenRoad)
            printf("Road %d: GREEN (%d sec)\n", i+1, greenTime);
        else
            printf("Road %d: RED\n", i+1);
    }
}

// Function to simulate countdown
void countdown(int time) {
    while(time > 0) {
        printf("Time left: %d sec\r", time);
        fflush(stdout);
        sleep(1);
        time--;
    }
    printf("\n");
}

int main() {
    int traffic[ROADS];
    char choice;

    printf("===== SMART TRAFFIC MONITORING SYSTEM =====\n");

    do {
        printf("\nEnter number of vehicles on each road:\n");

        for(int i = 0; i < ROADS; i++) {
            printf("Road %d: ", i+1);
            scanf("%d", &traffic[i]);
        }

        // Find road with highest traffic
        int greenRoad = findMax(traffic);

        // Dynamic timing (basic logic)
        int greenTime = traffic[greenRoad] * 2;

        if(greenTime < 10)
            greenTime = 10; // minimum time

        // Display signals
        displaySignals(greenRoad, greenTime);

        // Simulate signal time
        printf("\nSignal running...\n");
        countdown(greenTime);

        // Reduce traffic (simulation of vehicles passing)
        traffic[greenRoad] = 0;

        printf("\nDo you want to continue simulation? (y/n): ");
        scanf(" %c", &choice);

    } while(choice == 'y' || choice == 'Y');

    printf("\nSimulation Ended.\n");

    return 0;
}