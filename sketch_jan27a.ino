

#include <Servo.h>
#include <SoftwareSerial.h>
#include "DHT.h"

// Pin Definitions
#define DHTPIN 2
#define DHTTYPE DHT11
#define SOIL_SENSOR A0
#define RELAY_PIN1 6
#define RELAY_PIN2 8
#define LDR_SENSOR A4
#define LED_PIN1 7
#define LED_PIN2 9
#define IR_SENSOR 4
#define DOOR_SERVO_PIN 13
#define SPRINKLER_SERVO_PIN 11
#define FLAME_SENSOR 3
#define BUZZER 5
#define TRIG_PIN 12
#define ECHO_PIN 10
#define RX_PIN 0
#define TX_PIN 1
#define THRESHOLD 800
#define MAX_DISTANCE 7
#define MIN_DISTANCE 3

DHT dht(DHTPIN, DHTTYPE);
Servo sprinklerServo;
Servo doorservo;
SoftwareSerial BT(RX_PIN, TX_PIN);

void setup() {
    Serial.begin(9600);
    BT.begin(9600);

    dht.begin();
    pinMode(SOIL_SENSOR, INPUT);
    pinMode(RELAY_PIN1, OUTPUT);
    pinMode(RELAY_PIN2, OUTPUT);
    pinMode(LDR_SENSOR, INPUT);
    pinMode(LED_PIN1, OUTPUT);
    pinMode(LED_PIN2, OUTPUT);
    pinMode(BUZZER, OUTPUT);
    pinMode(FLAME_SENSOR, INPUT);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(IR_SENSOR, INPUT);

    digitalWrite(RELAY_PIN1, LOW); 
    digitalWrite(RELAY_PIN2, LOW); 
    doorservo.attach(DOOR_SERVO_PIN);
    doorservo.write(0);

    sprinklerServo.attach(SPRINKLER_SERVO_PIN);
    sprinklerServo.write(0);
}

void loop() {
    readTemperatureHumidity();
    checkMotionDetector();
    checkSoilMoisture();
    checkLightLevel();
    checkFlame();
    checkWaterLevel();
    delay(2000);
}

// Temperature & Humidity Sensor
void readTemperatureHumidity() {
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (isnan(h) || isnan(t)) {
        Serial.println("Failed to read from DHT sensor!");
    } else {
        Serial.print("Humidity: "); Serial.print(h); Serial.print(" %\t");
        Serial.print("Temperature: "); Serial.print(t); Serial.println(" °C");
    }
}

// Motion Detector
void checkMotionDetector() {
    int Irvalue = digitalRead(IR_SENSOR);
    if (Irvalue == LOW) {
        Serial.println("Motion detected! Opening door...");
        doorservo.write(0);
        delay(100);
    } else {
        Serial.println("No motion. Closing door...");
        doorservo.write(90);
    }
    delay(100);
}

/// Soil Moisture & Sprinkler System
void checkSoilMoisture() {
    int moistureValue = analogRead(SOIL_SENSOR);  
    Serial.print("Soil Moisture Level: ");
    Serial.println(moistureValue);  

    // Define soil moisture levels (Adjust based on your sensor)
    if (moistureValue >= 300 && moistureValue < 700) {
        Serial.println("Status: Moist soil - Good condition, NO water needed");
        digitalWrite(RELAY_PIN1, HIGH);
        sprinklerServo.write(0);
    } else {
        Serial.println("Soil is dry, water needed.");
        digitalWrite(RELAY_PIN1, LOW);
        sprinklerServo.write(90);
        delay(1000);
    }

    Serial.println("---------------------");
}


// Light Sensor (LDR)
void checkLightLevel() {
    int lightValue = analogRead(LDR_SENSOR); 
    Serial.print("Light Intensity: ");
    Serial.println(lightValue);

    if (lightValue < THRESHOLD) { 
        digitalWrite(LED_PIN1, LOW);
        digitalWrite(LED_PIN2, LOW); 
        Serial.println("Bright light detected! LED OFF..");
    } else { 
        digitalWrite(LED_PIN1, HIGH); 
         digitalWrite(LED_PIN2, HIGH);
        Serial.println("Low light deteted! LED On.");
    }

    delay(500); 
}


// Flame Detection with Water Sprinkler
void checkFlame() {
    int fireDetected = digitalRead(FLAME_SENSOR);
    if (fireDetected == LOW) {
        Serial.println("Fire detected! Activating sprinkler...");
        digitalWrite(RELAY_PIN2, LOW);
        sprinklerServo.write(90);
        digitalWrite(BUZZER, HIGH);
        delay(5000);
    } else {
        Serial.println("No fire detected.");
        digitalWrite(RELAY_PIN2, HIGH);
        sprinklerServo.write(0);
        digitalWrite(BUZZER, LOW);
    }
}

// Ultrasonic Sensor for Water Level Monitoring
long getDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    
    long duration = pulseIn(ECHO_PIN, HIGH, 30000);
    if (duration == 0) {
        Serial.println("No echo received! Returning max distance.");
        return MAX_DISTANCE;
    }

    long distance = duration * 0.034 / 2;
    if (distance > 50) {
        Serial.println("Unrealistic distance detected, ignoring.");
        return MAX_DISTANCE;
    }
    return distance;
}
void checkWaterLevel() {
    short distance = getDistance();
    Serial.print(" Distance : ");
     Serial.print(distance);
      Serial.println(" cm");

    if (distance > MAX_DISTANCE) {  
        Serial.println("Water level is LOW! Sending alert...");
        BT.println("Water Level LOW");
    } else if (distance < MIN_DISTANCE) {  
        Serial.println("Water level is HIGH! Sending alert...");
        BT.println("Water Level HIGH");
    } else {  
        Serial.println("Water level is Normal.");
        BT.println("Water Level Normal");
    }
}