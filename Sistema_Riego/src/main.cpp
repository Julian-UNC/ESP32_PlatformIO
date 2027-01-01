#include <Arduino.h>

const byte planters = 4;  //cantidad de macetas
#define hum_read 35       //pin de lectura
#define mux_pin_1 25      //pines del mux
#define mux_pin_2 26
#define mux_pin_3 27  
//control de riego
byte valves[planters] = {13, 14, 15, 16};
#define pump 17
uint16_t readings[planters];
//variables de tiempo para el regado
unsigned long period = 2500;
unsigned long last = 0;

void pin_setup();                 //configuracion inicial de los pintes
void set_channel(byte channel);   //selecciona el canal del mux
void get_readings();              //lee cada sensor y calcula la humedad de cada maceta
void manage_valves();             //abre y cierra las valvulas y enciende y apaga la bomba

void setup(){
  Serial.begin(115200);
  pin_setup();
}

void loop(){
  if (millis() - last >= period)
  {
    last = millis();  
    get_readings();
    manage_valves();  
  }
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