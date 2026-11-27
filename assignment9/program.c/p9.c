#include <stdio.h>
#include <stdlib.h>

// Data structure matching the slide
typedef struct {
    int id;            // Field/Plot ID
    float moisture;    // Soil moisture (%)
    float temperature; // Temperature (°C)
    float humidity;    // Humidity (%)
    int cropHealth;    // Crop health index (1 to 10)
    float latitude;    // GPS Latitude
    float longitude;   // GPS Longitude
} FieldData;

// Function to collect data and store it in a file
void storeFieldData(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    int n;
    printf("Enter the number of field/plot readings to store: ");
    scanf("%d", &n);

    FieldData data;
    for (int i = 0; i < n; i++) {
        printf("\n--- Enter details for Plot %d ---\n", i + 1);
        printf("Field/Plot ID: ");
        scanf("%d", &data.id);

        printf("Soil Moisture (%%): ");
        scanf("%f", &data.moisture);

        printf("Temperature (°C): ");
        scanf("%f", &data.temperature);

        printf("Humidity (%%): ");
        scanf("%f", &data.humidity);

        printf("Crop Health (1-10): ");
        scanf("%d", &data.cropHealth);

        printf("GPS Latitude: ");
        scanf("%f", &data.latitude);

        printf("GPS Longitude: ");
        scanf("%f", &data.longitude);

        fwrite(&data, sizeof(FieldData), 1, fp);
    }

    fclose(fp);
    printf("\nData successfully stored in '%s'.\n", filename);
}

// Function to read stored data and generate field-monitoring reports
void generateReport(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file for reading!\n");
        return;
    }

    FieldData data;
    int irrigationCount = 0;

    printf("\n============================= FIELD MONITORING REPORT =============================\n");
    printf("%-8s %-10s %-10s %-10s %-10s %-20s %-15s\n",
           "Plot ID", "Moisture", "Temp(°C)", "Humidity", "Health", "GPS (Lat, Lon)", "Irrigation");
    printf("-----------------------------------------------------------------------------------\n");

    while (fread(&data, sizeof(FieldData), 1, fp)) {
        // Identify if irrigation is required (Moisture < 30% or Temp > 35°C with Moisture < 40%)
        int needsIrrigation = (data.moisture < 30.0) || (data.temperature > 35.0 && data.moisture < 40.0);

        printf("%-8d %-10.2f %-10.2f %-10.2f %-10d (%.4f, %.4f)   %-15s\n",
               data.id,
               data.moisture,
               data.temperature,
               data.humidity,
               data.cropHealth,
               data.latitude,
               data.longitude,
               needsIrrigation ? "REQUIRED" : "Not Needed");

        if (needsIrrigation) {
            irrigationCount++;
        }
    }

    printf("===================================================================================\n");
    printf("Total areas requiring immediate irrigation: %d\n", irrigationCount);

    fclose(fp);
}

int main() {
    const char *filename = "field_data.dat";

    storeFieldData(filename);
    generateReport(filename);

    return 0;
}
