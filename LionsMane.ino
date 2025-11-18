/*
Lion's Mane:
Lion’s Mane is the common name for the fungus species Hericium erinaceus. 
It grows on hardwoods (dead or wounded trees) in temperate regions 
(North America, Europe, parts of Asia) and forms distinctive spines/hanging “teeth” rather than gills. 
Based on Paul Stamets Research, the Lion's Mane Mushroom goes through three main stages:

1. Colonization (mycelium growth)

What happens: Mycelium spreads through the substrate.
Ideal conditions:
	•	Temperature: 21–24°C
	•	Humidity: Not important (bag is closed)
	•	Light (lux): 0 – light is not required
	•	CO₂: High CO₂ is fine (no air exchange needed)

Notes:
	•	Keep it warm, still, and in the dark/low light.
	•	Mycelium gets thick and white.

2. Primordia Formation (Baby Mushroom “Pins” Form)

This is the MOST sensitive stage for Lion’s Mane.

Ideal conditions:
	•	Temperature: 13–16°C
	•	Humidity: 95–100%
	•	Light: ~200–500 lux (like indirect sunlight or a bright room)
	•	CO₂: < 800 ppm (needs fresh air!)

What triggers primordia:
	•	Drop in temperature
	•	Increase in fresh air
	•	Some light

What it looks like:
Tiny white spines or “pom-pom” blobs forming on the block.

3. Fruiting (Mushrooms Growing Large)

Primordia grow into full Lion’s Mane mushrooms.

Ideal conditions:
	•	Temperature: 16–21°C
	•	Humidity: 85–95%
	•	Light: ~500–1,000 lux (same as a bright plant-growing room)
	•	CO₂: < 600 ppm (needs lots of fresh air to avoid “spaghetti Lion’s Mane”)

Notes:
	•	Too much CO₂ = long noodles, no dense pom-pom shape.
	•	Too little humidity = yellow, dry tips.
*/

//----------------------------------------------------
// LIBRARIES
//----------------------------------------------------
#include "DHT.h" // This is the library for the DHT Sensor
#include <LiquidCrystal.h> // This is the library for the LCD Screen

//----------------------------------------------------
// DEFINITIONS
//----------------------------------------------------

// For the DHT Sensor
#define DHTPIN 4       // the Arduino pin to which the DATA of the DHTSensor is connected to 
#define DHTTYPE DHT11  // the type of Sensor (I have a DHT11 but it also could be a DHT22 for a later upgrade)

//----------------------------------------------------
// VARIABLES
//----------------------------------------------------


// LCD pin mapping: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(10, 11, 17, 16, 15, 14);  // Initializing the lcd object with the applicable Arduino Pins

DHT dht(DHTPIN, DHTTYPE); // Initializing the dht object with the applicable Pin and Type

// Arduino Pin Connections
const int photoPin = A5; // Photoresistor

const int yellowLEDPin = 5; // Temp
const int greenLEDPin = 6; // Hum
const int redLEDPin = 7; // Light

const int buzzerPin = 13; // Buzzer
const int buttonPin = 3; // Button

// Thresholds for the required environments
volatile int luxthresholdtop = 1000;
volatile int luxthresholdbottom = 0;
volatile int tempthresholdtop = 40;
volatile int tempthresholdbottom = 0;
volatile int humthresholdtop = 100;
volatile int humthresholdbottom = 0;

const char* stage = "No stage set";

// Button related variables
volatile int mode = 0;
volatile bool buttonPressed = false; // Flag set by interrupt
volatile unsigned long lastInterruptTime = 0; // For debounce
const unsigned long debounceDelay = 200;      // 200 ms debounce

const int numReadings = 10; // To calcualte the average of 10 analog readings

//----------------------------------------------------
// FUNCTIONS
//----------------------------------------------------

// Interrupt Service Routine (ISR)
// Since a button can "wiggle" and appear to have pushed several 
// times even though it was just pushed once we are debouncing it:
void buttonISR() {
  unsigned long currentTime = millis();
  if (currentTime - lastInterruptTime > debounceDelay) {
    // If the distance between a pressed button to the last time it got pressed exceeds the debounce Delay:
    buttonPressed = true;    // Set flag
    // I determine that the button got pressed and set the applicable variable to true.
    lastInterruptTime = currentTime;
    // I also set the lastInterruptTime to the time of now. 
  }
}

// Since analog reads (like buttons) can fluctuate in their readings I am 
// taking 100 readings and calculating its average.
float calculateAveragetemp(){
  int sumADCtemp = 0;
  for (int i = 0; i < numReadings; i++){
    float rawADCtemp = dht.readTemperature();
  	sumADCtemp += rawADCtemp;
    delay(20); // short distance between readings
  }
  return sumADCtemp / float(numReadings);
}

float calculateAveragehum(){
  int sumADChum = 0;
  for (int i = 0; i < numReadings; i++){
    float rawADChum = dht.readHumidity();
  	sumADChum += rawADChum;
    delay(20); // short distance between readings
  }
  return sumADChum / float(numReadings);
}

float calculateAveragelight() {
  int sumADClight = 0;
  for (int i = 0; i < numReadings; i++) {
    int rawADClight = analogRead(photoPin);
    sumADClight += rawADClight;
    delay(20);
  }
  return sumADClight / float(numReadings);
}

float calculatelux(float light) {
  // Calculate LDR resistance
  float R_LDR = 10000.0 * (1023.0 / light - 1.0);
  // Convert to lux
  float lux = pow((R_LDR / 10000.0), -1.4) * 500.0;
  return lux;
}

void alarm(int LEDPin, String MoreLess, String item){
    digitalWrite(LEDPin, HIGH);
    //tone(buzzerPin, 1200, 150);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(MoreLess);
    lcd.print(": ");
    lcd.setCursor(0, 1);
    lcd.print(item);

    Serial.print(MoreLess);
    Serial.print(": ");
    Serial.println(item);

    delay(1000);
}

void printout(float lux, float lightPercent, float humidity, float temperature){

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Lux: ");
  Serial.print(lux);
  Serial.print(" (");
  Serial.print(lightPercent, 1);
  Serial.println("%)");

  // LCD output
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Lux: ");
  lcd.print(lux);

  delay(1000); // every 2 seconds
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hum: ");
  lcd.print(humidity, 1);
  lcd.print("%");

  delay(1000); // every 2 seconds

}

void printmode(int mode){
  switch (mode) {
    case 1:
      stage = "Colonization";
      break;
    case 2:
      stage = "Primordia";
      break;
    case 3:
      stage = "Fruiting";
      break;
    default:
      stage = "No Stage set";
      break;
  }

  Serial.print("Mode: ");
  Serial.println(stage);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Mode: ");
  lcd.setCursor(0, 1);
  lcd.print(stage);

  delay(1000);
}

//----------------------------------------------------
// SETUP FUNCTION
//----------------------------------------------------

void setup() {
  // INITIALIZATIONS:
  Serial.begin(9600); // Serial Output

  dht.begin(); // DHT Sensor

  lcd.begin(16, 2); // LCD Screen

  pinMode(yellowLEDPin,OUTPUT); // yellow LED
  pinMode(redLEDPin,OUTPUT); // red LED
  pinMode(greenLEDPin,OUTPUT); // green LED

  pinMode(buzzerPin,OUTPUT); // Buzzer

  pinMode(buttonPin, INPUT_PULLUP); // Button

  // Attach interrupt: triggers on FALLING edge (button press)
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, FALLING);

  // FIRST PRINT OUTS AND SETTINGS:
  Serial.println("DHT11 test starting...");
  lcd.print("Initializing...");

  digitalWrite(redLEDPin,LOW); // red LED OFF
  digitalWrite(yellowLEDPin,LOW); // yellow LED OFF
  digitalWrite(greenLEDPin,LOW); // green LED OFF
}

//----------------------------------------------------
// LOOP FUNCTION
//----------------------------------------------------

void loop() {
  // Every new loop starts by turning all LEDs off:
  digitalWrite(redLEDPin,LOW);
  digitalWrite(yellowLEDPin,LOW);
  digitalWrite(greenLEDPin,LOW);
  //delay(1000);

  // Sensor Readings

  float light = calculateAveragelight();
  float lightPercent = (light / 1023.0) * 100.0;
  float lux = calculatelux(light);
  float humidity = calculateAveragehum();
  float temperature = calculateAveragetemp(); // Celsius

  if (buttonPressed) {
    // When the button got pressed:
    Serial.println("Button was pressed!");
    mode++; // I am increasing the mode stage

    //-----------------------------------------
    // Mode: Colonization
    //-----------------------------------------

    if (mode == 1){

      // Setting the applicable thresholds:
      luxthresholdtop = 3000; // NA Should be in darkness
      luxthresholdbottom = 0; // NA
      tempthresholdtop = 24;
      tempthresholdbottom = 21;
      humthresholdtop = 100; // NA Should have no humidity
      humthresholdbottom = 0; // NA

      // Print out mode
      printmode(1);
    }

    //-----------------------------------------
    // Mode: Primordia
    //-----------------------------------------

    if (mode == 2){

      // Setting the applicable thresholds:
      luxthresholdtop = 500; // NA
      luxthresholdbottom = 200; // NA
      tempthresholdtop = 16;
      tempthresholdbottom = 13;
      humthresholdtop = 100; 
      humthresholdbottom = 95; 

      printmode(2);
    }

    //-----------------------------------------
    // Mode: Fruiting
    //-----------------------------------------
    if (mode == 3){

      // Setting the applicable thresholds:
      luxthresholdtop = 1000; 
      luxthresholdbottom = 500; 
      tempthresholdtop = 21;
      tempthresholdbottom = 16;
      humthresholdtop = 95; 
      humthresholdbottom = 85; 

      printmode(3);
      mode = 0;
    }
    buttonPressed = false; 
  }


  //-----------------------------------------
  // INSTRUCTIONS
  //-----------------------------------------

  if (humidity < humthresholdbottom){
    alarm(greenLEDPin, "More", "Humidity");
  }

  if (humidity > humthresholdtop){
    alarm(greenLEDPin, "Less", "Humidity");
  }

  if (lux > luxthresholdtop){
    alarm(redLEDPin, "Less", "Light");
  }

  if (lux < luxthresholdbottom){
    alarm(redLEDPin, "More", "Light");
  }

  if (temperature > tempthresholdtop){
    alarm(yellowLEDPin, "Lower", "Temperature");
  }

  if (temperature < tempthresholdbottom){
    alarm(yellowLEDPin, "Higher", "Temperature");
  }

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }
  printout(lux, lightPercent, humidity, temperature);
}