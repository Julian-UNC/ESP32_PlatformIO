#include <Arduino.h>
#include <Wire.h>             //para el uso de I2C
#include <Adafruit_GFX.h>     //para el uso del display OLED
#include <Adafruit_SSD1306.h> //para el uso del display OLED

#define planters 4    //cantidad de macetas
#define hum_read 35   //pin de lectura
#define mux_pin_1 25  //pines del mux
#define mux_pin_2 26
#define mux_pin_3 27
byte valves[planters] = {13, 14, 15, 16};   //pines de las valvulas
#define pump 17                             //pin de la bomba
uint16_t readings[planters];                //lecturas de la humedad de cada maceta
unsigned long period = 2500;  //periodo de chequeo de humedad
unsigned long last = 0;       //registro de ultimo chequeo
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); //inicializo el objeto con las caracteristicas apropiadas
//uso el ancho y alto correspondientes y -1 porque no hay pin de reset
#define messages 5
String disp_messages[messages];  //almacena los mensajes para mostrar en el display

void pin_setup();                 //configuracion inicial de los pintes
void set_channel(byte channel);   //selecciona el canal del mux
void get_readings();              //lee cada sensor y calcula la humedad de cada maceta
void manage_valves();             //abre y cierra las valvulas y enciende y apaga la bomba
void display_setup();             //inicializa y configura el display
void loop_dipslay();              //muestra los mensajes correspondientes en el display
void set_disp_hum();                  //carga los mensajes de humedad para mostrar en el display

void setup(){
  Serial.begin(115200);
  pin_setup();
  display_setup();
}

void loop(){
  if (millis() - last >= period)
  {
    last = millis();  
    get_readings();
    manage_valves();
    set_disp_hum();  
  }
  loop_display();
}

void pin_setup(){
  //control del multiplexor
  pinMode(mux_pin_1, OUTPUT);
  pinMode(mux_pin_2, OUTPUT);
  pinMode(mux_pin_3, OUTPUT);
  //señal de salida del mux
  pinMode(hum_read, INPUT);
  //control de riego
  pinMode(pump, OUTPUT);
  for (int i = 0; i < sizeof(valves) / sizeof(valves[0]); i++)
  {
    pinMode(valves[i], OUTPUT);
  }  
  //pone todas las salidas en bajo
  digitalWrite(pump, LOW);
  for (int i = 0; i < sizeof(valves) / sizeof(valves[0]); i++)
  {
    digitalWrite(valves[i], LOW);
  }
  digitalWrite(mux_pin_1, LOW);
  digitalWrite(mux_pin_2, LOW);
  digitalWrite(mux_pin_3, LOW);
}

void set_channel(byte channel){   
  digitalWrite(mux_pin_1, bitRead(channel, 0));
  digitalWrite(mux_pin_2, bitRead(channel, 1));
  digitalWrite(mux_pin_3, bitRead(channel, 2));
}

void get_readings(){
  for (byte i = 0; i < planters; i++)
  {
    set_channel(i*2);
    delayMicroseconds(100);
    readings[i] = analogRead(hum_read);   //lee el primer sensor
    set_channel(i*2+1);                       //pasa al siguiente
    delayMicroseconds(100);
    readings[i] += analogRead(hum_read);  //lee el segundo sensor
    readings[i] = readings[i] / 2;        //promedia los dos, cada maceta tiene dos sensores
    Serial.println("Lectura de maceta: " + String(i) + " = " + String(readings[i]));
  }
}

void manage_valves(){
  bool pump_needed = false;
  for (byte i = 0; i < planters; i++)
  { //abre la valvula si hay baja humedad
    if (readings[i] < 1000) 
    {
        digitalWrite(valves[i], HIGH);
    }//cierra la valvula si hay alta humedad
    else if (readings[i] > 2400) 
    {   
        digitalWrite(valves[i], LOW);
    }//si alguna valvula se abre, se necesita la bomba
    if (digitalRead(valves[i]) == HIGH) 
    {
        pump_needed = true;
    }
  } //se enciende la bomba
  digitalWrite(pump, pump_needed ? HIGH : LOW);
}

void display_setup(){
  //inicializacion y comprobacion del display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("SSD1306 allocation failed");
    for(;;); // Don't proceed, loop forever
  }
  delay(2000);  //tiempo de inicialiacion del dipslay
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println(" Inicializacion Completada ");
  display.display();
}

void loop_display(){
  display.clearDisplay();
  byte cursor = 0;
  for (byte i = 0; i < messages; i++)
  {
    display.setCursor(0, cursor);
    display.println(disp_messages[i]);
    cursor += 12;   //el tamaño de un renglón
  }
  display.display();
}

void set_disp_hum(){
  disp_messages[0] = "       HUMEDAD";
  for (byte i = 1; i < messages; i++)
  {
    disp_messages[i] = "Hum " + String(i) + " = " + String(readings[i-1] * 100 / 4095) + "%";
  }
}

/*
Creditos a:
Random Nerd Turorials https://randomnerdtutorials.com/
*/