#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <Arduino.h>

// Pines de encoders (según la imagen de la placa)
#define ENCODER_LEFT_A 0    // C1_M1 (GPIO0)
#define ENCODER_LEFT_B 4    // C1_M2 (GPIO4)
#define ENCODER_RIGHT_A 1   // C2_M1 (GPIO1)
#define ENCODER_RIGHT_B 3   // C2_M2 (GPIO3)

// Variables para encoders (extern para acceso desde otros archivos)
extern volatile long encoderLeftCount;
extern volatile long encoderRightCount;
extern int leftMotorCorrection;
extern int rightMotorCorrection;

// Declaraciones de funciones
void setupMotors();
void moveMotors(int leftSpeed, int rightSpeed);
void setupEncoders();
void calculateMotorCorrection();
long getEncoderLeftCount();
long getEncoderRightCount();
void resetEncoders();

#endif