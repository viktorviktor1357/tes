 #include <SPI.h> //библиотеки
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define B 3950 // B-коэффициент
#define SERIAL_R 90 // сопротивление последовательного резистора, 100 Ом
#define THERMISTOR_R 4350 // номинальное сопротивления термистора, 5 кОм
#define NOMINAL_T 25 // номинальная температура (при которой TR = 1-00 кОм)
const byte tempPin = A0; //пин с которого считывается ввольтаж
Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32, &Wire);
//byte compteur;

void setup() {
 	Serial.begin(9600);
 	display.begin(SSD1306_SWITCHCAPVCC, 0x3C); 
 	display.display();
 	delay(1000);
 	display.clearDisplay(); 
 	display.display();
 	display.setTextSize(1);
 	display.setTextColor(WHITE);
 	
  display.setTextSize(2);
  display.clearDisplay(); // вывод на дисплей
 	display.setCursor(0, 0);
 	//display.print("KST_kst");
 	display.display();
 	delay(4000);
  display.setTextSize(1);
}
void loop() {
 	int V = analogRead( tempPin ); // расчет температуры
  float tr = 1023.0 / V - 1;
  tr = SERIAL_R / tr;
  float temperatur;
  temperatur = tr / THERMISTOR_R; 
  temperatur = log(temperatur);
  temperatur /= B; 
  temperatur += 1.0 / (NOMINAL_T + 273.15); 
  temperatur = 1.0 / temperatur; 
  temperatur -= 273.15; 
  Serial.println(temperatur);

 	display.clearDisplay(); // вывод на дисплей температуры
 	display.setCursor(0, 0);
 	display.print("Temperatura: ");
 	display.println(temperatur);
 	display.display();
 	delay(1000);
}  
