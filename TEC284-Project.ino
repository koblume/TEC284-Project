/* Required libraries: 
a.	Grove – LCD RGB Backlight By: Seeed Studio: https://github.com/Seeed-Studio/Grove_LCD_RGB_Backlight
b.	Grove Temperature And Humidity Sensor By: Seeed Studio: https://github.com/Seeed-Studio/Grove_Temperature_And_Humidity_Sensor
c.	U8g2 By: Oliver: https://github.com/olikraus/u8g2
*/
// Grove board display
#include <U8x8lib.h>
U8X8_SSD1306_128X64_ALT0_HW_I2C u8x8(U8X8_PIN_NONE);
// Humidity sensor
#include <DHT.h>
DHT dht(3, DHT11);
// Temperature and Hudmity sensor library
#include <Grove_Temperature_And_Humidity_Sensor.h>
// RGB display libaries
#include <rgb_lcd.h>
// Initalizes lcd variable for Grove LCD 
rgb_lcd lcd;

// Global variables for data used in multiple functions
int menuNum = 0;
// Sensor variables for storing current value for light, temperature, and humidity sensors
int lumen = 0;
float temperature = 0;
int humidity = 0;
// Stores if button is pressed (true) or released (false) 
bool buttonState = digitalRead(6);

void setup() {
  dht.begin();
  // Configures number of columns and rows for Grove LCD 
  lcd.begin(16,2);
  // Initializes OLED display
  u8x8.begin();
  // Button input pin
  pinMode(6, INPUT);
  // Grove LCD RGB backlight output pin
  pinMode(4, OUTPUT);
  // Displays initial display messages on Grove Beginner Kit and LCD display
  instructions();
}

void loop() {  
  buttonCheck();
  // Runs while first menu is selected by the user
  while(menuNum == 1){
    // Runs temperatureCheck() function to temperature on LCD display
    temperatureCheck();
    //delay(1000);
    buttonCheck();
  }
  // Runs humidity function while the second menu is selected
  while(menuNum == 2){
    // Runs humidityCheck() function to humidity data on LCD display
    humidityCheck();
    delay(1000);
    buttonCheck();
  }
  // Runs while the 3rd menu is selected by the user
  while(menuNum == 3){
    // Runs light sensor function to display light value on LCD display
    lightCheck();
    delay(1000);
    // Checks button state using buttonCheck() function
    buttonCheck();
  }
  // Checks if the user is past the 3rd menu
  if(menuNum == 4){
    // Turns off the Grove Beginner Kit LED
    digitalWrite(4, LOW);
    instructions();
    delay(1000);
    buttonCheck();
  }
}

// insturctions() function displays the program's instructions on the 
// OLED display and Grove LCD
void instructions(){
  // Initializes the built in OLED display on Grove Beginner Kit 
  u8x8.setFlipMode(1);
  u8x8.setFont(u8x8_font_chroma48medium8_r);
  // Positions the text cursor to first line of OLED display
  u8x8.setCursor(0,0);
  u8x8.println("Hold the button");
  // Positions the text cursor to second line of OLED display
  u8x8.setCursor(0,1);
  u8x8.println("to cycle sensor");

  // Displays beginning message on LCD display
  lcd.clear();
  // Sets the RGB backlight to light blue
  lcd.setRGB(0,0,150);
  // Positions the text cursor to first line of LCD display
  lcd.setCursor(0, 0);
  lcd.print("Hold the button");
  // Positions the text cursor to second line of LCD display
  lcd.setCursor(0, 1);
  lcd.println("to cycle sensors");
  menuNum = 0;
}

// This function checks if the button is pressed or relased
void buttonCheck(){
  // Adds a 3 second delay to avoid skipping multiple menus
  delay(3000);
  buttonState = digitalRead(6);
  // Checks if button is currently pressed
  if(buttonState == HIGH){
    // Increments the menu value to switch to next sensor
    menuNum++;
  }
}

// This function displays current temperature reading from the Grove sensor
void temperatureCheck(){
  temperature = dht.readTemperature();
  temperature = (temperature * 9 / 5) + 32;
  // Checks if temperature is 73 degrees fahrenheit or higher
  if (temperature >= 73){
    // Sets RGB of backlight to red
    lcd.setRGB(255, 0, 0);
    // Checks if temperature is between 70 and 73 degrees fahrenheit
  } else if (temperature >= 70 && temperature < 73){
    // Sets RGB of backlight to green
    lcd.setRGB(0, 255, 0);
  }
  // If temperature is less than 70 degrees fahrenheit
  else{
    // Sets RGB of backlight to blue
    lcd.setRGB(0, 0, 200);
  }
  // Displays temperature data on the Grove LCD
  lcd.clear();
  lcd.print("Temperature: ");
  lcd.setCursor(0, 1);
  lcd.print(temperature);
  lcd.print("F");
}

// This function uses the humidity sensor to display the room's 
// current value to the Grove LCD
void humidityCheck(){
  // Reads current humidity value and stores the humidity value 
  humidity = dht.readHumidity();

  // Checks if humidity is greater than 60%
  if(humidity >= 60){
    // Sets RGB of backlight to red
    lcd.setRGB(255, 0, 0);
  }
  // Checks if humidity is between 60 than 40%
  else if(humidity < 60 && humidity >= 40){
    // Turns the RGB backlight to green
    lcd.setRGB(0, 255, 0);
  }
  // Checks if humidity is less than 40%
  else{ 
    // Sets RGB of backlight to green   
    lcd.setRGB(150, 150, 0);
  }
  lcd.clear();
  // Displays the humidity data on the Grove LCD
  lcd.print("Humidity: ");
  lcd.print(humidity);
  lcd.print("%");
}

// This function obtains the lumen value from the Grove Beginner Kit
void lightCheck(){
  // Stores the light sensor's lumen value to the lumen variable
  lumen = analogRead(6);
  // Checks if the room is brighter than 500 lumens
  if(lumen > 500){
    // Turns off the Grove LED
    digitalWrite(4, LOW);
    // Changes the RGB display backlight to bright yellow
    lcd.setRGB(255, 255, 0);
  }
  // Checks if the room is between 300 and 500 lumens
  else if(lumen < 500 && lumen > 300){
    //Turns off the Grove LED
    digitalWrite(4, LOW);
    // Changes the RGB display backlight to yellow
    lcd.setRGB(200, 200, 0);
  }
  // Checks if the room is between 150 and 300 lumens
  else if(lumen < 300 && lumen > 150){
    //Turns off the Grove LED
    digitalWrite(4, LOW);
    // Changes the RGB display backlight to yellow with low brightness 
    lcd.setRGB(120, 120, 0);
  }
  // Checks if the room is between 50 and 150 lumens
  else if(lumen > 50 && lumen < 150){
    // Turns off the Grove LED
    digitalWrite(4, LOW);
    // Changes the RGB display backlight to lower brightness
    lcd.setRGB(50, 50, 0);
  }
  // If lumens is less than 50
  else{
    // Turns on the Grove LED
    digitalWrite(4, HIGH);
    // Changes the hue of the RGB display to a dim yellow
    lcd.setRGB(10, 10, 0);
  }
  lcd.clear();
  // Displays the light data on the Grove LCD
  lcd.print("Light value: ");
  lcd.setCursor(0, 1);
  lcd.print(lumen);
  lcd.print(" lm");
}