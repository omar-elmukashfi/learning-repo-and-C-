// MPU6050
#include"MPU6050.h"
#include<Wire.h>

MPU6050 mpu;

int16_t ax, ay, az;
int16_t gx, gy, gz;

unsigned long prev_time;
float delta_time;

float Input = 0;
float pitch_acc, roll_acc;
float pitch_gyro = 0, roll_gyro = 0;
float pitch = 0, roll = 0;

void setup() {
  // put your setup code here, to run once:
  Wire.begin(8, 9);
  Serial.begin(9600);
  /*Initialize device and check connection*/
  Serial.println("Initializing MPU...");
  mpu.initialize();

  /*Use the code below to change accel/gyro offset values*/
  Serial.println("Updating internal sensor offsets...\n");
  mpu.setXAccelOffset(-4208.00000);
  mpu.setYAccelOffset(4252.00000);
  mpu.setZAccelOffset(9410.00000);
  mpu.setXGyroOffset(-114.00000);
  mpu.setYGyroOffset(-254.00000);
  mpu.setZGyroOffset(-46.00000);

  
}

void loop() {
  // put your main code here, to run repeatedly:

  updateIMU();
  
  Serial.println(pitch);
  // Serial.println(roll);
  

}

void updateIMU(){
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  
  float axf = (float)ax;
  float ayf = (float)ay;
  float azf = (float)az;

  pitch_acc = atan2(axf, sqrt(ayf * ayf + azf * azf)) * 180 / PI;
  roll_acc = atan2(ayf, sqrt(axf * axf + azf * azf)) * 180 / PI;

  delta_time = (millis() - prev_time) / 1000.0;
  prev_time = millis();

  float gx_f = gx / 131.0;
  float gy_f = gy / 131.0;

  roll_gyro += gx_f * delta_time;
  pitch_gyro -= gy_f * delta_time;

  pitch = 0.96 * pitch_gyro + 0.04 * pitch_acc;
  roll = 0.96 * roll_gyro + 0.04 * roll_acc;

  Input = pitch;
}



