// Define PIR sensor pins
#define PIR_SENSOR1 D7  
#define PIR_SENSOR2 D5  
#define PIR_SENSOR3 D2  
#define BUZZER D0       

// Define Gas sensor and LED pins
#define GAS_SENSOR A0   
#define GAS_LED D4      

void setup() {
    pinMode(PIR_SENSOR1, INPUT);
    pinMode(PIR_SENSOR2, INPUT);
    pinMode(PIR_SENSOR3, INPUT);
    pinMode(BUZZER, OUTPUT);
    pinMode(GAS_LED, OUTPUT);
    
    digitalWrite(BUZZER, LOW); 
    digitalWrite(GAS_LED, LOW); 
    Serial.begin(9600);
}

void loop() {
    // PIR Sensor Readings
    int motion1 = digitalRead(PIR_SENSOR1);
    int motion2 = digitalRead(PIR_SENSOR2);
    int motion3 = digitalRead(PIR_SENSOR3);

    // Gas Sensor Reading
    int gasValue = analogRead(GAS_SENSOR); 

    // Motion Detection Logic
    if (motion1 == HIGH) {
        Serial.println("Motion detected by Sensor 1!");
        digitalWrite(BUZZER, HIGH);
        delay(1000);
    } else if (motion2 == HIGH) {
        Serial.println("Motion detected by Sensor 2!");
        digitalWrite(BUZZER, HIGH);
        delay(1000);
    } else if (motion3 == HIGH) {
        Serial.println("Motion detected by Sensor 3!");
        digitalWrite(BUZZER, HIGH);
        delay(1000);
    } else {
        digitalWrite(BUZZER, LOW);
        Serial.println("No motion detected.");
    }

    // Gas Detection Logic
    if (gasValue <= 100) {
        digitalWrite(GAS_LED, HIGH); 
        Serial.print("Gas Level: ");
        Serial.println(gasValue);
    } else {
        digitalWrite(GAS_LED, LOW); 
    }

    delay(100); 
}




