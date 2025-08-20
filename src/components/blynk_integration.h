#ifndef BLYNK_INTEGRATION_H
#define BLYNK_INTEGRATION_H

#include <BlynkSimpleEsp32.h>

// Blynk and WiFi credentials
#define BLYNK_TEMPLATE_ID "TMPLXXXXXX"  // Replace with your template ID
#define BLYNK_TEMPLATE_NAME "Relay Control"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"  // Replace with your auth token

// WiFi credentials
extern char ssid[];
extern char pass[];
extern char auth[];

// Blynk functions
void updateBlynk();
void initializeBlynk();

#endif // BLYNK_INTEGRATION_H
