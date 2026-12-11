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
  Serial.println();
  
  jammer.begin();
}

void loop() {
  bool jamming = jammer.isJamming();
  
  if (!jamming) {
    // Wait for start command
    while (Serial.available()) {
      char c = Serial.read();
      if (c == 's' || c == 'S') {
        Serial.println("\n--- Starting Jam ---");
        jammer.startJamming(Jammer::getTransceiverCount());
        return; // Return to continue main loop after start
      } else if (c == 'c' || c == 'C') {
        showStatus();
      } else if (c == '?' || c == 'h') {
        printHelp();
      }
    }
    
    delay(50);
    return;
  }

  // Jamming is active - call jam() in a non-blocking way and check for stop
  
  // Check timeout via Jammer's method (sets jamming=false when expired)
  jammer.checkTimeout();
  
  // If jamming ended due to timeout, call stop before returning to wait branch
  if (!jammer.isJamming()) {
    jammer.stop();
    return;
  }

  if (millis() > jammer.getNextJamMs()) {
    jammer.jam();
  }
  
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 's' || c == 'S') {
      jammer.stop();
      return;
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

void showStatus() {
  Serial.println("-----------------------------------------");
  Serial.printf("Max transceivers: %d\n", Jammer::getTransceiverCount());
  Serial.println("Measured RSSI: unavailable");
  Serial.println("Radio activity and channels: unverified");
  Serial.println("-----------------------------------------");
}

void printHelp() {
  Serial.println("\n=== Commands ===");
  Serial.println("s/S - Start from idle or request stop while active");
  Serial.println("a/A - Change active transceiver count: enter 0 cancel or 1-9");
  Serial.println("c/C - Show configuration and measurement availability");
  Serial.println("h/? - This help message");
  Serial.println();
}

void changeActiveCount() {
  uint8_t newCount = 0;
  bool success = false;
  
  Serial.println("\nEnter '0' to cancel, or a digit 1-5:");
  
  while (!success) {
    if (Serial.available()) {
      char c = Serial.read();

      if (c == 's' || c == 'S') {
        jammer.stop();
        return;
      }
      
      // Cancel with '0'
      if (c == '0') {
        Serial.println("Change cancelled");
        return;
      }
      
      // Check for single digit (1-5)
      if (c >= '1' && c <= '9') {
        newCount = c - '0';
        uint8_t maxAllowed = Jammer::getTransceiverCount();
        
        if (newCount > maxAllowed) {
          Serial.printf("Max is %d, using max\n", maxAllowed);
          jammer.startJamming(maxAllowed);
          success = true;
        } else {
          jammer.stop();
          jammer.startJamming(newCount);
          success = true;
        }
      }
    }
    delay(100);
  }
  
  Serial.printf("Active transceivers changed to: %d\n", newCount);
}
