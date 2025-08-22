/******************************************
*************  ESP-32 EMISOR  *************

PROYECTO FINAL TRANSMISIÓN DIGITAL
INGENIERÍA EN TELECOMUNICACIONES 
UNIVERSIDAD DISTRITAL FRANCISCO JOSÉ DE CALDAS

AUTORES 

*   JHONATTAN GONZÁLEZ
*   LEIDER ALFONSO
*   MICHAEL COY

*******************************************

EL SIGUIENTE ARCHIVO CONTIENE LO SIGUIENTE
- Lectura de datos del micrófono y serial
- ADC de 8 bits
- Modulación FDM de los datos
- DAC salida a la antena emisora
- Posible salida Serial 2 para visualizar
datos en computador

********************************************
*******************************************/

#include <Arduino.h>
#include <driver/adc.h>
#include <driver/dac.h>



/// PINES
//#define PIN     2
#define RXD2 16
#define TXD2 17
#define DacOut 25


int datamultiplex[14568]; // Paquete completo
int datamultiplex2[10000]; // Paquete completo
int bytesincro[8];
int bytecompare[8];
int chares[576];




int dataReceived=0;
int datas=0;
int datassincro=0;

bool flag=false;
bool flaglectura=true;
bool sonar=false;
int value=0;

int datasonido[3000];
int countsound=7;
int countchar=7;
int datasound=0;
int valoradc=0;


/// FUNCIONES
void exportdata();

void generarSenoidal(float frecuencia);
void lecturadata();


/// SETUP LOOP

void setup() {// Comienzo
  vTaskDelay(2000 / portTICK_PERIOD_MS);
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  
  analogReadResolution(12);
  pinMode(DacOut, OUTPUT);
//  dac_output_enable(DAC_CHANNEL_1);
  bool bit=1;
  for (int z=0 ; z<8 ; z++){
    bytecompare[z]=bit;
    bit = !bit;
  }
}

void loop() {
  delayMicroseconds(100);
  lecturadata();
  if(datas>24567){
          datas=0;
          bytesincro[0]=0;
          bytesincro[2]=0;
          bytesincro[4]=0;
          bytesincro[6]=0;
          flag=true;
          flaglectura=true;
      }
  if(flaglectura){
      Serial.print(dataReceived);
      if(bytesincro[0]==0 && dataReceived==1){
          datassincro=0;
          bytesincro[datassincro]=dataReceived;
      }
      else if(bytesincro[0]==1 && dataReceived==0){
          
          if (bytesincro[datassincro-1]==1){
              bytesincro[datassincro]=dataReceived;
          }
          else{
              bytesincro[0]=0;
              bytesincro[2]=0;
              bytesincro[4]=0;
              bytesincro[6]=0;
              datassincro=0;
          }
      }
      else if(bytesincro[0]==1 && dataReceived==1){
        
          if (bytesincro[datassincro-1]==0){
              bytesincro[datassincro]=dataReceived;
          }
          else{
              bytesincro[0]=0;
              bytesincro[2]=0;
              bytesincro[4]=0;
              bytesincro[6]=0;
              datassincro=0;
          }
      }
      if(datassincro==7){
          datas=-1;
          flaglectura=false;
      }
  }
  else{
      if(datas<576){
        chares[datas]=dataReceived;
        if(countchar>-1){
          if(dataReceived==1){value=1;}
          else{value=0;}
          if(value==1){
            valoradc = valoradc + 2^(countsound);
          }
          else{
            valoradc = valoradc;
            
          }
          
        }
        countsound--;
        if(countsound==-1){
          
          if(datasound==3000){datasound=0;sonar=true;}
          datasonido[datasound]=valoradc;
          valoradc=0;
          countsound=7;
          datasound++;
        }
      }
      else{
        
        
        if(dataReceived==0){value=1;}
        else{value=0;}

        //sonido[i-576]=value;

        if(countsound>-1){
          if(value==1){
            valoradc = valoradc + 2^(countsound);
          }
          else{
            valoradc = valoradc;
            
          }
          
        }
        countsound--;
        if(countsound==-1){
          
          if(datasound==3000){datasound=0;sonar=true;}
          datasonido[datasound]=valoradc;
          valoradc=0;
          countsound=7;
          datasound++;
        }

      }
      
      //if(datas<14567){datamultiplex[datas]=dataReceived;}
      //else {datamultiplex2[datas]=dataReceived;}
      //    if(datas>24567){
      //        datas=0;
      //        bytesincro[0]=0;
      //        bytesincro[2]=0;
      //        bytesincro[4]=0;
      //        bytesincro[6]=0;
      //        flag=true;
      //        flaglectura=true;
      //    }

      
      
      
      

  }    
  
  if(datassincro>7){
    datassincro=0;
  }
  


  exportdata();
  
}

void generarSenoidal(float f) { // se calcula una onda senoidal con 13 veces mas muestreos para uqe nos de una onda de 1 KHz
  if(sonar){
    for (int deg=0;deg<3000;deg++){ 
      Serial.print(datasonido[deg]);
      Serial.print(' ');
      dacWrite(DacOut, datasonido[deg]);
      delayMicroseconds(75);
    }
    sonar=false;
    Serial.println();
  }
  
  
}



void exportdata(){
  int sound=8;
  if(flag){
    
    generarSenoidal(1);
    flag=false;
  }
}




void lecturadata(){
  if (Serial2.available()) { // Lectura Caracter serial
    datas++;
    datassincro++;
    char receivedChar = Serial2.read();  // Leer el carácter del puerto serial
    if(receivedChar=='0')       dataReceived =  0;
    else if(receivedChar=='1')  dataReceived =  1;
    else                        dataReceived = -1;
    
  }
}

