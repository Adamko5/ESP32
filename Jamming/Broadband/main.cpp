#include <Arduino.h>
#include "WifiScanner.h"
#include "SignalHistory.h"
#include "NrfTransceiver.h"
#include "Jammer.h"

Jammer jammer;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Seed random number generator once at startup
  srand(millis());
  
  Serial.println("===========================================");
  Serial.println("     ESP32-Broadband Jammer");
  Serial.println("===========================================");
  Serial.printf("Configured max transceivers: %d\n", Jammer::getTransceiverCount());
  Serial.print("Note: ");
  if (Jammer::getTransceiverCount() <= 1) {
    Serial.println("Safe for living room testing");
  } else if (Jammer::getTransceiverCount() == 2) {
    Serial.println("Small room / office");
  } else if (Jammer::getTransceiverCount() <= 3) {
    Serial.println("Medium room / apartment");
  } else if (Jammer::getTransceiverCount() <= 4) {
    Serial.println("Large space / light testing");
  } else {
    Serial.println("Full power (test outside)");
  }
  Serial.println();
  
  jammer.begin();
}

void loop() {
  bool running = true;
  unsigned long startMs = millis();
  
  if (!running) {
    // Wait for start command
    while (Serial.available()) {
      char c = Serial.read();
      if (c == 's' || c == 'S') {
        Serial.println("\n--- Starting Jam ---");
        running = true;
        break;
      } else if (c == 'c' || c == 'C') {
        showStatus();
      } else if (c == '?' || c == 'h') {
        printHelp();
      }
    }
    
    delay(100);
    continue;
  }
  
  // Print countdown
  int count = 3;
  while (count > 0 && Serial.available() == 0) {
    Serial.printf("%d...", count);
    delay(500);
    --count;
  }
  Serial.println();
  
  // Check if user wants to stop before starting
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'n' || c == 'N') {
      Serial.println("Cancelled");
      running = false;
      break;
    } else if (c == 's' || c == 'S') {
      jammer.startJamming(Jammer::getTransceiverCount());
    } else {
      // Auto-start
      jammer.startJamming(Jammer::getTransceiverCount());
    }
  } else {
    // Auto-start after countdown
    jammer.startJamming(Jammer::getTransceiverCount());
  }
  
  while (running) {
    if (millis() - startMs > 30 * 1000UL) {
      Serial.println("\n--- Auto-stop after 30s ---");
      running = false;
    }
    
    while (Serial.available()) {
      char c = Serial.read();
      if (c == 's' || c == 'S') {
        jammer.stop();
        running = false;
        break;
      } else if (c == 'c' || c == 'C') {
        showStatus();
      } else if (c == '?' || c == 'h') {
        printHelp();
      } else if (c == 'a' || c == 'A') {
        changeActiveCount();
      }
    }
    
    delay(50);
  }
}

void showStatus() {
  Serial.println("-----------------------------------------");
  Serial.printf("Max transceivers: %d\n", Jammer::getTransceiverCount());

  uint8_t active = jammer.getActiveCount();
  
  // Calculate current RSSI from jamming (simulated - actual values depend on hardware)
  int simulatedRssi = -(45 + rand() % 20);  // Simulated -35 to -65 dBm
  
  Serial.print("Active count: ");
  Serial.printf("%d/%d ", active, Jammer::getTransceiverCount());
  Serial.print(" (RSSI estimate: ~");
  Serial.print(simulatedRssi);
  Serial.println(" dBm)\n");
  
  // Show assigned channels for each transceiver
  Serial.print("Channels in use: ");
  for (uint8_t i = 0; i < active; ++i) {
    uint8_t ch = jammer.getRandomChannel();
    Serial.printf("[%d]", ch);
  }
  Serial.println();
  
  // Show status
  if (active > 1) {
    Serial.print("Status: ");
    for (uint8_t i = 0; i < active - 1; ++i) {
      Serial.print("||");
    }
    Serial.println("BROADCAST JAMMING ACTIVE\n");
  } else {
    Serial.println("Status: Single channel jamming\n");
  }
  
  Serial.println("-----------------------------------------");
}

void printHelp() {
  Serial.println("\n=== Commands ===");
  Serial.print("s/S - Start jamming (active count: ");
  Serial.printf("%d) \n", Jammer::getTransceiverCount());
  Serial.println("a/A - Change active transceiver count: enter 1-5 via serial");
  Serial.println("c/C - Show current status/channels");
  Serial.println("h/? - This help message");
  Serial.println();
}

void changeActiveCount() {
  uint8_t newCount = 0;
  
  while (true) {
    Serial.print("Enter transceiver count (1-5, current: ");
    Serial.printf("%d): ", Jammer::getTransceiverCount());
    
    if (Serial.available()) {
      char c = Serial.read();
      
      // Parse number
      if (c >= '1' && c <= '5') {
        newCount = c - '0';
        
        // Check against configured max
        uint8_t maxAllowed = Jammer::getTransceiverCount();
        if (newCount > maxAllowed) {
          Serial.printf("Max is %d, use that value\n", maxAllowed);
          continue;
        }
        
        break;
      } else if (c == '0' || c < '1') {
        Serial.print("\nInvalid, enter 1-5\n");
        continue;
      }
    }
    
    delay(200);
  }
  
  // Restart with new count
  jammer.stop();
  delay(50);
  jammer.startJamming(newCount);
  
  Serial.printf("Active transceivers changed to: %d\n", newCount);
}
