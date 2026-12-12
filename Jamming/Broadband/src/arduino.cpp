#include <Arduino.h>
#include <cstdlib>
#include "Jammer.h"

namespace {

bool readActiveCommands();

Jammer jammer(readActiveCommands);
bool awaitingCount = false;
uint8_t pendingCount = 0;

void showStatus() {
  Serial.println("-----------------------------------------");
  Serial.printf("Max transceivers: %d\n", Jammer::getTransceiverCount());
  Serial.println("Pin Configuration (Final Plan):");
  Serial.printf("  Radio 1: MOSI=GPIO23, SCK=GPIO18, MISO=GPIO19, CSN=GPIO26, CE=GPIO25\n");
  Serial.printf("  Radio 2: CSN=GPIO27, CE=GPIO33 (MOSI/SCK/MISO shared)\n");
  Serial.printf("  Radio 3: CSN=GPIO32, CE=GPIO22 (MOSI/SCK/MISO shared)\n");
  Serial.println("Measured RSSI: unavailable");
  Serial.println("RF activity and shutdown are unverified");
  Serial.println("Software deadline: 45 seconds from start, checked by polling");
  Serial.println("-----------------------------------------");
}

void printHelp() {
  Serial.println("\n=== Commands ===");
  Serial.println("s/S - Start from idle or request stop while active");
  Serial.println("a/A - Change active transceiver count while active");
  Serial.println("c/C - Show configuration and measurement availability");
  Serial.println("h/? - This help message");
}

bool readActiveCommands() {
  // Process only the bytes already queued so the cutoff gets checked again.
  for (int remaining = Serial.available(); remaining > 0; --remaining) {
    const int command = Serial.read();
    if (command == 's' || command == 'S') return true;

    if (command == 'c' || command == 'C') {
      showStatus();
    } else if (command == '?' || command == 'h') {
      printHelp();
    } else if (command == 'a' || command == 'A') {
      awaitingCount = true;
      Serial.printf("Enter '0' to cancel, or a digit 1-%d:\n", Jammer::getTransceiverCount());
    } else if (awaitingCount && command == '0') {
      awaitingCount = false;
      Serial.println("Change cancelled");
    } else if (awaitingCount && command >= '1' && command <= '9') {
      const uint8_t requestedCount = command - '0';
      const uint8_t maxCount = Jammer::getTransceiverCount();
      pendingCount = requestedCount > maxCount ? maxCount : requestedCount;
      awaitingCount = false;
    }
  }
  return false;
}

void clearSessionInput() {
  awaitingCount = false;
  pendingCount = 0;
  // A queued stop belongs to the session that just ended.
  for (int remaining = Serial.available(); remaining > 0; --remaining) {
    Serial.read();
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  srand(millis());

  Serial.println("===========================================");
  Serial.println("     ESP32-Broadband Jammer");
  Serial.println("===========================================");
  Serial.printf("Configured max transceivers: %d\n", Jammer::getTransceiverCount());
  Serial.println();

  jammer.begin();
}

void loop() {
  if (!jammer.isJamming()) {
    while (Serial.available()) {
      const int command = Serial.read();
      if (command == 's' || command == 'S') {
      // Use all configured radios by default
      jammer.startJamming(Jammer::getTransceiverCount());
      if (!jammer.isJamming()) clearSessionInput();
      return;
      }
      if (command == 'c' || command == 'C') {
        showStatus();
      } else if (command == '?' || command == 'h') {
        printHelp();
      }
    }
  } else {
    if (!jammer.stopIfRequested()) {
      if (pendingCount != 0) {
        const uint8_t count = pendingCount;
        pendingCount = 0;
        if (jammer.setActiveCount(count)) {
          Serial.printf("Configured active transceivers: %d\n", count);
        }
      } else if (!awaitingCount) {
        jammer.jam();
      }
    }
    if (!jammer.isJamming()) clearSessionInput();
  }

  delay(Jammer::JamDurationMs);
}
