#include <Arduino.h>
#include "WifiScanner.h"
#include "SignalHistory.h"
#include "NrfTransceiver.h"
#include "Jammer.h"

Jammer jammer;

void setup() {
  Serial.begin(115200);
  delay(1000);
  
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
  srand(millis());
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
  
  // Show which transceivers are configured
  uint8_t active = Jammer::getTransceiverCount();
  Serial.print("Active count: ");
  if (active <= MaxChannels) {
    Serial.printf("%d ", active);
  } else {
    Serial.print(">13 ");
  }
  
  // Show channel usage pattern (simulated)
  Serial.print("\nStatus: ");
  for (uint8_t i = 0; i < Jammer::getTransceiverCount(); ++i) {
    uint8_t ch = jammer.getRandomChannel();
    Serial.printf("[%d]", ch);
  }
  Serial.println();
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
