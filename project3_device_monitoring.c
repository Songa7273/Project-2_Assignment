#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TEMPERATURE 1
#define PRESSURE 2
#define VOLTAGE 3

struct Device {
    char name[30];
    int type;
    union {
        float temperature;
        int pressure;
        float voltage;
    } reading;
};

void process_device(struct Device* device, void (*callback)(struct Device*));
void temperature_monitor(struct Device* device);
void pressure_monitor(struct Device* device);
void battery_monitor(struct Device* device);
void critical_alert_monitor(struct Device* device);
void generate_random_readings(struct Device* devices, int count);
void display_all_devices(struct Device* devices, int count);
void free_memory(struct Device** devices);

void temperature_monitor(struct Device* device) {
    printf("\n[TEMPERATURE MONITOR]\n");
    printf("Device: %s\n", device->name);
    printf("Reading: %.2f°C\n", device->reading.temperature);
    
    if (device->reading.temperature > 80.0) {
        printf("Status: CRITICAL - Overheating!\n");
    } else if (device->reading.temperature > 60.0) {
        printf("Status: WARNING - High temperature\n");
    } else if (device->reading.temperature < 0.0) {
        printf("Status: WARNING - Below freezing\n");
    } else {
        printf("Status: NORMAL\n");
    }
}

void pressure_monitor(struct Device* device) {
    printf("\n[PRESSURE MONITOR]\n");
    printf("Device: %s\n", device->name);
    printf("Reading: %d Pa\n", device->reading.pressure);
    
    if (device->reading.pressure > 120000) {
        printf("Status: CRITICAL - Excessive pressure!\n");
    } else if (device->reading.pressure > 100000) {
        printf("Status: WARNING - High pressure\n");
    } else if (device->reading.pressure < 80000) {
        printf("Status: WARNING - Low pressure\n");
    } else {
        printf("Status: NORMAL\n");
    }
}

void battery_monitor(struct Device* device) {
    printf("\n[BATTERY MONITOR]\n");
    printf("Device: %s\n", device->name);
    printf("Reading: %.2fV\n", device->reading.voltage);
    
    if (device->reading.voltage < 3.0) {
        printf("Status: CRITICAL - Battery very low!\n");
        printf("Action: Replace battery immediately\n");
    } else if (device->reading.voltage < 3.5) {
        printf("Status: WARNING - Battery low\n");
        printf("Action: Charge soon\n");
    } else if (device->reading.voltage > 4.5) {
        printf("Status: WARNING - Overvoltage detected\n");
    } else {
        printf("Status: NORMAL\n");
        float percentage = ((device->reading.voltage - 3.0) / 1.2) * 100;
        printf("Battery Level: %.1f%%\n", percentage);
    }
}

void critical_alert_monitor(struct Device* device) {
    printf("\n[CRITICAL ALERT SYSTEM]\n");
    printf("Device: %s | ", device->name);
    
    int critical = 0;
    
    switch(device->type) {
        case TEMPERATURE:
            printf("Type: Temperature Sensor\n");
            printf("Reading: %.2f°C\n", device->reading.temperature);
            if (device->reading.temperature > 85.0 || 
                device->reading.temperature < -10.0) {
                critical = 1;
            }
            break;
            
        case PRESSURE:
            printf("Type: Pressure Sensor\n");
            printf("Reading: %d Pa\n", device->reading.pressure);
            if (device->reading.pressure > 125000 || 
                device->reading.pressure < 75000) {
                critical = 1;
            }
            break;
            
        case VOLTAGE:
            printf("Type: Voltage Sensor\n");
            printf("Reading: %.2fV\n", device->reading.voltage);
            if (device->reading.voltage < 2.8 || 
                device->reading.voltage > 4.8) {
                critical = 1;
            }
            break;
    }
    
    if (critical) {
        printf(">>> CRITICAL ALERT: Immediate action required! <<<\n");
    } else {
        printf("Status: All parameters within safe limits\n");
    }
}

void process_device(struct Device* device, void (*callback)(struct Device*)) {
    if (callback != NULL) {
        callback(device);
    }
}

void generate_random_readings(struct Device* devices, int count) {
    const char* temp_names[] = {"CPU_Sensor", "GPU_Sensor", "Ambient_Temp", "Storage_Temp"};
    const char* pressure_names[] = {"Pump_A", "Pump_B", "Tank_Monitor", "Hydraulic_System"};
    const char* voltage_names[] = {"Battery_Pack_1", "Battery_Pack_2", "Solar_Cell", "Power_Supply"};
    
    for (int i = 0; i < count; i++) {
        int type = (rand() % 3) + 1;
        struct Device* current = devices + i;
        current->type = type;
        
        switch(type) {
            case TEMPERATURE:
                strcpy(current->name, temp_names[rand() % 4]);
                current->reading.temperature = (rand() % 120) - 10.0 + 
                                              ((float)(rand() % 100) / 100.0);
                break;
                
            case PRESSURE:
                strcpy(current->name, pressure_names[rand() % 4]);
                current->reading.pressure = 70000 + (rand() % 60000);
                break;
                
            case VOLTAGE:
                strcpy(current->name, voltage_names[rand() % 4]);
                current->reading.voltage = 2.5 + ((float)(rand() % 250) / 100.0);
                break;
        }
    }
}

void display_all_devices(struct Device* devices, int count) {
    printf("\n========================================\n");
    printf("  ALL DEVICE READINGS\n");
    printf("========================================\n");
    
    struct Device* ptr = devices;
    
    for (int i = 0; i < count; i++, ptr++) {
        printf("\nDevice %d: %s\n", i + 1, ptr->name);
        
        switch(ptr->type) {
            case TEMPERATURE:
                printf("Type: Temperature | Reading: %.2f°C\n", 
                       ptr->reading.temperature);
                break;
            case PRESSURE:
                printf("Type: Pressure | Reading: %d Pa\n", 
                       ptr->reading.pressure);
                break;
            case VOLTAGE:
                printf("Type: Voltage | Reading: %.2fV\n", 
                       ptr->reading.voltage);
                break;
        }
    }
}

void free_memory(struct Device** devices) {
    if (*devices != NULL) {
        free(*devices);
        *devices = NULL;
    }
}

int main() {
    srand(time(NULL));
    
    printf("========================================\n");
    printf("  DEVICE MONITORING SIMULATOR\n");
    printf("========================================\n");
    printf("  Student ID: 0719325524\n");
    printf("  Custom Callback: Critical Alert Monitor\n");
    printf("========================================\n\n");
    
    int device_count = 10;
    struct Device* devices = (struct Device*)malloc(device_count * sizeof(struct Device));
    
    if (devices == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    printf("Allocated memory for %d devices at address: %p\n", 
           device_count, (void*)devices);
    
    generate_random_readings(devices, device_count);
    
    // Display all devices
    display_all_devices(devices, device_count);
    
    // Callback function pointers
    void (*temp_callback)(struct Device*) = temperature_monitor;
    void (*pressure_callback)(struct Device*) = pressure_monitor;
    void (*battery_callback)(struct Device*) = battery_monitor;
    void (*critical_callback)(struct Device*) = critical_alert_monitor;
    
    // Process each device with appropriate callback using pointer traversal
    printf("\n\n========================================\n");
    printf("  PROCESSING DEVICES WITH CALLBACKS\n");
    printf("========================================\n");
    
    struct Device* ptr = devices;
    
    for (int i = 0; i < device_count; i++, ptr++) {
        printf("\n--- Processing Device %d ---\n", i + 1);
        
        switch(ptr->type) {
            case TEMPERATURE:
                process_device(ptr, temp_callback);
                break;
            case PRESSURE:
                process_device(ptr, pressure_callback);
                break;
            case VOLTAGE:
                process_device(ptr, battery_callback);
                break;
        }
    }
    
    // Run critical alert monitoring on all devices
    printf("\n\n========================================\n");
    printf("  CRITICAL ALERT MONITORING\n");
    printf("========================================\n");
    
    ptr = devices;
    
    for (int i = 0; i < device_count; i++, ptr++) {
        printf("\n--- Checking Device %d ---\n", i + 1);
        process_device(ptr, critical_callback);
    }
    
    int choice;
    
    do {
        printf("\n\n=== Device Monitoring Menu ===\n");
        printf("1. Display All Devices\n");
        printf("2. Generate New Random Readings\n");
        printf("3. Monitor Specific Device\n");
        printf("4. Run Critical Alert Check\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                display_all_devices(devices, device_count);
                break;
                
            case 2:
                generate_random_readings(devices, device_count);
                printf("\nNew readings generated successfully!\n");
                display_all_devices(devices, device_count);
                break;
                
            case 3: {
                int device_num;
                printf("Enter device number (1-%d): ", device_count);
                scanf("%d", &device_num);
                
                if (device_num < 1 || device_num > device_count) {
                    printf("Invalid device number!\n");
                    break;
                }
                
                struct Device* selected = devices + (device_num - 1);
                
                switch(selected->type) {
                    case TEMPERATURE:
                        process_device(selected, temp_callback);
                        break;
                    case PRESSURE:
                        process_device(selected, pressure_callback);
                        break;
                    case VOLTAGE:
                        process_device(selected, battery_callback);
                        break;
                }
                break;
            }
            
            case 4:
                ptr = devices;
                for (int i = 0; i < device_count; i++, ptr++) {
                    printf("\n--- Device %d ---\n", i + 1);
                    process_device(ptr, critical_callback);
                }
                break;
                
            case 5:
                printf("\nExiting monitoring system...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 5);
    
    free_memory(&devices);
    printf("Memory freed successfully.\n");
    
    return 0;
}
