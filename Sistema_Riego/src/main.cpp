#include <Arduino.h>

//cantidad de macetas
const byte planters = 4;

// Sensado de la humedad
byte  sensors[4] = {32, 33, 34, 35};

// Sistema de regado
byte valves[4] = {13, 14, 15, 16};
#define pump 17

void pin_setup(); //configuracion inicial de los pintes
int get_hum(byte planter); //mide la

void setup() {
  Serial.begin(115200);
  pin_setup();
}

void loop(){
  // verifica si alguna maceta tiene baja humedad
  for (int i = 0; i < planters; i++)
  {
    if (get_hum(i) < 1000) //mide la humedad
    {
      digitalWrite(valves[i], HIGH);  //abre la valvula correspondiente
      Serial.println("Humedad de la maceta " + String(i) + ": " + String(get_hum(i)));
      delay(10);
      digitalWrite(pump, HIGH);       //prende la bomba 
    }    
  }
  // verifica se alguna maceta tiene alta humedad
  for (int i = 0; i < planters; i++)
  {
    if (get_hum(i) > 2400) //mide la humedad
    { 
      digitalWrite(valves[i], LOW);  //cierra la valvula correspondiente
    }    
  }
  // si la bomba esta prendida, verifica si hay que apagarla
  if (digitalRead(pump) == HIGH)
  {
    byte count = 0;
    for (int i = 0; i < sizeof(valves) / sizeof(valves[0]); i++)
    {
      if(digitalRead(valves[i]) == HIGH)
      {
        count ++;
      }
    }
    if(count == 0){
      digitalWrite(pump, LOW);
    }
  }
  
}

void pin_setup(){
  // Initialize the input variables as inputs
  for (int i = 0; i < sizeof(sensors) / sizeof(sensors[0]); i++)
  {
    pinMode(sensors[i], INPUT);
  }
  
  // Initialize the output variables as outputs
  pinMode(pump, OUTPUT);
  for (int i = 0; i < sizeof(valves) / sizeof(valves[0]); i++)
  {
    pinMode(valves[i], OUTPUT);
  }
  
  // Set outputs to LOW
  digitalWrite(pump, LOW);
  for (int i = 0; i < sizeof(valves) / sizeof(valves[0]); i++)
  {
    digitalWrite(valves[i], LOW);
  }
}

int get_hum(byte planter) {
    return analogRead(sensors[planter]);
} 

