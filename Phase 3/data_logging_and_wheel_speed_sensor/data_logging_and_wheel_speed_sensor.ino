#include <SPI.h>
#include <SD.h>


const int analogPin  = A0;  
const int CS_PIN = 10;

int baseline = 512;
float RPM = 0;
int RPMcount = 0;
unsigned long RPMfirsttime = 0;
unsigned long RPMsecondtime = 0;
unsigned long RPMdifftime = 0;
unsigned long lasteventTime = 0;

char filename[13];

bool wasabove = false;

File file;

float RPMcalc(float time){
  if (time <=0){
    return 0;
  }
  else{
    return 60.0 / time;
  }
}


void createNewFile() {
  int fileNumber = 1;

  do {
    sprintf(filename, "DATA%d.TXT", fileNumber);
    fileNumber++;
  } 
  while (SD.exists(filename));

  file = SD.open(filename, FILE_WRITE);

  if (file) {
    Serial.print("Created new file: ");
    Serial.println(filename);
    file.close();
  }
  else {
    Serial.println("Could not create file!");
  }
}


void setup() {
  Serial.begin(9600);

  if (!SD.begin(CS_PIN)) {
    Serial.println("FAILED: SD card not detected!");
    return;
  }
  Serial.println("SUCCESS: SD card detected!");

  createNewFile();

  long sum = 0;
  for (int i = 0; i < 50; i++) {
    sum += analogRead(analogPin);
    delay(5);
  }
  baseline = sum / 50;
  }


void loop() {

  float time = millis() / 1000.0;

  int raw   = analogRead(analogPin);
  int field = raw - baseline; 

  bool isabove = (field > 25);

  if (isabove && !wasabove){

    lasteventTime = millis();

    if (RPMcount == 0) {
      RPMfirsttime = millis();
      RPMcount = 1;
    }

    else {
      RPMsecondtime = millis();
      RPMdifftime = RPMsecondtime - RPMfirsttime;
      RPM = RPMcalc(RPMdifftime / 1000.0);
      RPMcount = 0;
    }
  }

  wasabove = isabove;

  // Set RPM to zero if no new measurement
  // has been completed for 60 seconds
  if (lasteventTime != 0 &&
    millis() - lasteventTime > 3000) {

  RPM = 0;
  RPMcount = 0;
  }

  // open the file
  file = SD.open(filename, FILE_WRITE);

  if (file){
    file.println(RPM);
    file.println(time);
    file.close();
  }
  else{
    Serial.println("Could not write to file");
  }

  Serial.print("RPM");
  Serial.print(RPM);
  Serial.print("\tfield:");
  Serial.println(field);


  delay(1);

}