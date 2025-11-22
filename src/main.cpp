#include <Arduino.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#define CE_PIN 2
#define CSN_PIN 4


RF24 radio(CE_PIN, CSN_PIN);  // "создать" модуль на пинах 9 и 10 Для Уно, пины 2 и 4 для ESP32
//RF24 radio(9,53); // для Меги

byte address[][6] = {"1Node", "2Node", "3Node", "4Node", "5Node", "6Node"}; //возможные номера труб

enum Type
{
  HOME = 1,   // Идентификатор радиопередатчика находящегося в доме
  OUTDOOR = 2,// идентификатор радиопередатчика находящегося на улице
};

float tx_data[8];

void setup() 
{
  Serial.begin(9600);         // открываем порт для связи с ПК
  radio.begin();              // активировать модуль
  radio.setAutoAck(1);        // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);    // (время между попыткой достучаться, число попыток)
  radio.enableAckPayload();   // разрешить отсылку данных в ответ на входящий сигнал
  radio.setPayloadSize(32);   // размер пакета, в байтах

  radio.openReadingPipe(1, address[0]);   // хотим слушать трубу 0
  radio.setChannel(0x60);     // выбираем канал (в котором нет шумов!)

  radio.setPALevel (RF24_PA_LOW);   // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS); // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  //должна быть одинакова на приёмнике и передатчике!
  //при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();        // начать работу
  radio.startListening(); // начинаем слушать эфир, мы приёмный модуль
  
}

void loop() 
{


  
  while (radio.available()) // слушаем эфир со всех труб
   {        
    radio.read(tx_data, sizeof(tx_data));  // чиатем входящий сигнал
   }
    Serial.print("Recieved: ");
    Serial.println();

        // температура
    Serial.print("Temperature ");
    Serial.println(tx_data[1]);

       // Влажность
    Serial.print("Humidity  ");
    Serial.println(tx_data[2]);

       // Давление
    Serial.print("Pressure  ");
    Serial.println(tx_data[3]);

    Serial.println();

        //Значение АЦП
    Serial.print("Значение АЦП    ");
    Serial.println(tx_data[5]);
    
        //Напряжение на батарее
    Serial.print("Напряжение на батарее ");
    Serial.println(tx_data[7]);

        //Напряжение на пине А0
    Serial.print("Напряжение на пине А0  ");
    Serial.println(tx_data[6]);

        //Процент заряда батареи
    Serial.print("Процент заряда батареи ");
    Serial.println(tx_data[4]);

    Serial.println(sizeof(tx_data));

    Serial.println();

    delay(3000);
  
}



