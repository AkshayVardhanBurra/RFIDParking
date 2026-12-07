#include <SPI.h>
#include <MFRC522.h>
#include <string.h>
#include "RFID.h"
#include "backup-sd-db.h"

// Data MUST be exactly 16 bytes long (pad with spaces or zeros if shorter) when writing.
byte firstName[16] = {"John            "};
byte lastName[16] = {"Dingle          "};

<<<<<<< HEAD
void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid_init();
  SD_Init();
  // SD_TestCode();

  Serial.println("Scan a MIFARE 1K card to write data...");
=======
void setup()
{
    Serial.begin(9600);
    SPI.begin();
    rfid_init();
    Serial.println("Scan a MIFARE 1K card to write data...");
>>>>>>> 87ddc449c13f5c059ab62701efe8966528e5679f
}

void loop()
{

    // CARD READING LOGIC:
    if (isCardTapped())
    {

        Serial.print("Card detected. UID:");
        for (byte i = 0; i < mfrc522.uid.size; i++)
        {
            Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
            Serial.print(mfrc522.uid.uidByte[i], HEX);
        }

        Serial.println();
        // Write 16 byte data
        writeFirstName(firstName);

        // Write 16 byte data
        writeLastName(lastName);

        // Read first name
        String firstName = readFirstName();
        Serial.println(firstName);

        // Read last name
        String lastName = readLastName();
        Serial.println(lastName);

<<<<<<< HEAD
  }
}


=======
        // Reset rfid card
        mfrc522.PICC_HaltA();
        mfrc522.PCD_StopCrypto1();
        delay(1500);
    }
}
>>>>>>> 87ddc449c13f5c059ab62701efe8966528e5679f
