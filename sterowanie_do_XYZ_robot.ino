//jednostki w mm
float aktualne_pos_X = 0;
float aktualne_pos_Y = 0;
float aktualne_pos_Z = 0;
const float margines_bledu = 0.1;
const float dlugosc_ramienia_1 = 5;
const float dlugosc_ramienia_2 = 5;
// import matematyki
#include <math.h>
// ustawianie i  tworzenie serwa
#include <ESP32Servo.h>
Servo serwo_1;
Servo serwo_2;
Servo serwo_3;
// przykładowe docelowe miejsce
const float docelowe_X = 10;
const float docelowe_Y = 10;
const float docelowe_Z = 3;

void sterowanie_XYZ_joystickiem (int joystick_X, int joystick_Y, int joystick_Z, int &osX, int &osY, int &osZ) {
  int ruch_szybko = 3; // zmiana w osiach o 3mm
  int ruch_wolno = 1; // zmiana w osiach o 1mm
  int tryb_dzialania = 1;
  int przesuniecie = (tryb_dzialania == 1) ? ruch_szybko : ruch_wolno;
    // joystick X
  if (joystick_X < 1600) {
    osX = -przesuniecie;
  }
  else if (joystick_X > 2100) {
    osX = przesuniecie;
  }
  else {
    osX = 0;
  }
  // joystick Y
  if (joystick_Y < 1600) {
    osY = -przesuniecie;
  }
  else if (joystick_Y > 2100) {
    osY = przesuniecie;
  }
  else {
    osY = 0;
  }
  // joystick Z
  if (joystick_Z <1600) {
    osZ = -przesuniecie;
  }
  else if (joystick_Z > 2100) {
    osZ = przesuniecie;
  }
  else {
    osZ = 0;
  }
}
float ruch_os_XYZ () {

} 

bool sprawdzanie_zasiengu (float docelowe_X,float docelowe_Y,float margines_bledu) {
  //obliczanie limitu min i max ramienia
  float min_limit = pow(dlugosc_ramienia_1 - dlugosc_ramienia_2,2);
  float max_limit = pow(dlugosc_ramienia_1 + dlugosc_ramienia_2,2);
  //sprawdzanie czy punkt leży w zasięgu ramienia
    if (docelowe_X * docelowe_X + docelowe_Y * docelowe_Y < min_limit - margines_bledu) {
    Serial.println("Punkt leży zbyt blisko");
    return false;
  }
  else if (docelowe_X *docelowe_X + docelowe_Y * docelowe_Y > max_limit + margines_bledu) {
    Serial.println("punkt leży poza maksymalnym zasięgiem");
    return false;
  }
  else {
    Serial.println("punkt leży w zasięgu");
    return true;
  }
}

bool wyznaczanie_x_y (float docelowe_X,float docelowe_Y,float margines_bledu, float &wynik_kat_bark, float &wynik_kat_lokiec) {
  if (sprawdzanie_zasiengu(docelowe_X, docelowe_Y, margines_bledu) == true) {
    float kat_pomocniczy_1 = atan2f(docelowe_Y, docelowe_X);

    float D = sqrtf(docelowe_X*docelowe_X + docelowe_Y*docelowe_Y);

    float kat_pomocniczy_2 = (dlugosc_ramienia_1*dlugosc_ramienia_1 + D*D - dlugosc_ramienia_2*dlugosc_ramienia_2) / (2*dlugosc_ramienia_1*D);
    kat_pomocniczy_2 = constrain(kat_pomocniczy_2, -1.0f, 1.0f);
    kat_pomocniczy_2 = acosf(kat_pomocniczy_2);

    float kat_pomocniczy_3 = (dlugosc_ramienia_1*dlugosc_ramienia_1 + dlugosc_ramienia_2*dlugosc_ramienia_2 - D*D) / (2*dlugosc_ramienia_1*dlugosc_ramienia_2);
    kat_pomocniczy_3 = constrain(kat_pomocniczy_3, -1.0f, 1.0f);
    kat_pomocniczy_3 = acosf(kat_pomocniczy_3);

    wynik_kat_bark = kat_pomocniczy_1 + kat_pomocniczy_2;
    wynik_kat_bark = degrees(wynik_kat_bark);

    wynik_kat_lokiec = degrees(kat_pomocniczy_3) - 180;
    return true;
  } else {return false;}
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  // float docelowe_X = Serial.parseInt("podaj docelowe X ");
  // float docelowe_Y = Serial.parseInt("podaj docelowe Y ");
  // float docelowe_Z = Serial.parseInt("podaj docelowe Z ");
    delay(1500);

}

void loop() {
  // put your main code here, to run repeatedly:
{ 
  // sprawdzanie_zasiengu (5,5,margines_bledu);
  // sprawdzanie_zasiengu (50,50,margines_bledu);
  // sprawdzanie_zasiengu (1,1,margines_bledu);
  // sprawdzanie_zasiengu (8,8,margines_bledu);
  // delay(3000);
  // float kat_bark;
  // float kat_lokiec;
  // wyznaczanie_x_y(7,3,margines_bledu,kat_bark,kat_lokiec);
  // Serial.println(kat_bark);
  // Serial.println(kat_lokiec);

  // delay(3000);
}







}
