#include "movement.h"

// Pines para control de motores
#define MOTOR_LEFT_PWM   2   // pwma
#define MOTOR_RIGHT_PWM  21  // pwmb
#define MOTOR_LEFT_DIR1  8   // ma1
#define MOTOR_LEFT_DIR2  7   // ma2
#define MOTOR_RIGHT_DIR1 10  // mb1
#define MOTOR_RIGHT_DIR2 20  // mb2
#define STANDBY_PIN      9   // stby

// Variables para encoders
volatile long encoderLeftCount = 0;
volatile long encoderRightCount = 0;
int leftMotorCorrection = 255;
int rightMotorCorrection = 255;

// Variables para el estado previo de los encoders
volatile uint8_t prevLeftState = 0;
volatile uint8_t prevRightState = 0;

// Interrupciones para encoder izquierdo
void IRAM_ATTR handleEncoderLeftA() {
  uint8_t state = digitalRead(ENCODER_LEFT_A) | (digitalRead(ENCODER_LEFT_B) << 1);
  if (state == (prevLeftState ^ 0x01) || state == (prevLeftState ^ 0x02)) {
    encoderLeftCount++;
  } else {
    encoderLeftCount--;
  }
  prevLeftState = state;
}

void IRAM_ATTR handleEncoderLeftB() {
  uint8_t state = digitalRead(ENCODER_LEFT_A) | (digitalRead(ENCODER_LEFT_B) << 1);
  if (state == (prevLeftState ^ 0x01) || state == (prevLeftState ^ 0x02)) {
    encoderLeftCount++;
  } else {
    encoderLeftCount--;
  }
  prevLeftState = state;
}

// Interrupciones para encoder derecho
void IRAM_ATTR handleEncoderRightA() {
  uint8_t state = digitalRead(ENCODER_RIGHT_A) | (digitalRead(ENCODER_RIGHT_B) << 1);
  if (state == (prevRightState ^ 0x01) || state == (prevRightState ^ 0x02)) {
    encoderRightCount++;
  } else {
    encoderRightCount--;
  }
  prevRightState = state;
}

void IRAM_ATTR handleEncoderRightB() {
  uint8_t state = digitalRead(ENCODER_RIGHT_A) | (digitalRead(ENCODER_RIGHT_B) << 1);
  if (state == (prevRightState ^ 0x01) || state == (prevRightState ^ 0x02)) {
    encoderRightCount++;
  } else {
    encoderRightCount--;
  }
  prevRightState = state;
}

void setupMotors() {
  // Configurar PWM
  ledcSetup(0, 2600, 8);  // Canal 0, 2600Hz, 8-bit
  ledcSetup(1, 2600, 8);  // Canal 1, 2600Hz, 8-bit
  
  // Asignar canales PWM a pines
  ledcAttachPin(MOTOR_LEFT_PWM, 0);
  ledcAttachPin(MOTOR_RIGHT_PWM, 1);
  
  // Configurar pines de dirección
  pinMode(MOTOR_LEFT_DIR1, OUTPUT);
  pinMode(MOTOR_LEFT_DIR2, OUTPUT);
  pinMode(MOTOR_RIGHT_DIR1, OUTPUT);
  pinMode(MOTOR_RIGHT_DIR2, OUTPUT);
  pinMode(STANDBY_PIN, OUTPUT);
  
  // Activar driver de motores
  digitalWrite(STANDBY_PIN, HIGH);
  
  // Configurar encoders
  setupEncoders();
}

void setupEncoders() {
  // Configurar pines de encoder como entradas con pull-up
  pinMode(ENCODER_LEFT_A, INPUT_PULLUP);
  pinMode(ENCODER_LEFT_B, INPUT_PULLUP);
  pinMode(ENCODER_RIGHT_A, INPUT_PULLUP);
  pinMode(ENCODER_RIGHT_B, INPUT_PULLUP);
  
  // Leer estado inicial
  prevLeftState = digitalRead(ENCODER_LEFT_A) | (digitalRead(ENCODER_LEFT_B) << 1);
  prevRightState = digitalRead(ENCODER_RIGHT_A) | (digitalRead(ENCODER_RIGHT_B) << 1);
  
  // Configurar interrupciones para encoders
  attachInterrupt(digitalPinToInterrupt(ENCODER_LEFT_A), handleEncoderLeftA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_LEFT_B), handleEncoderLeftB, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_RIGHT_A), handleEncoderRightA, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_RIGHT_B), handleEncoderRightB, CHANGE);
}

void moveMotors(int leftSpeed, int rightSpeed) {
  // Aplicar corrección basada en encoders
  calculateMotorCorrection();
  
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);
  
  // Aplicar factores de corrección
  int correctedLeftSpeed = leftSpeed * leftMotorCorrection / 255;
  int correctedRightSpeed = rightSpeed * rightMotorCorrection / 255;
  
  // MOTOR IZQUIERDO - Configuración normal
  if (correctedLeftSpeed < 0) {
    digitalWrite(MOTOR_LEFT_DIR2, HIGH);
    digitalWrite(MOTOR_LEFT_DIR1, LOW);
  } else {
    digitalWrite(MOTOR_LEFT_DIR2, LOW);
    digitalWrite(MOTOR_LEFT_DIR1, HIGH);    
  }
  
  // MOTOR DERECHO - INVERTIDO porque está montado en orientación opuesta
  if (correctedRightSpeed < 0) {    
    // Invertido: para avanzar, necesita la lógica opuesta al motor izquierdo
    digitalWrite(MOTOR_RIGHT_DIR2, LOW);
    digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  } else {
    digitalWrite(MOTOR_RIGHT_DIR2, HIGH);
    digitalWrite(MOTOR_RIGHT_DIR1, LOW);    
  }
  
  // Aplicar PWM con valores corregidos
  ledcWrite(0, abs(correctedLeftSpeed));
  ledcWrite(1, abs(correctedRightSpeed));
}

void calculateMotorCorrection() {
  static unsigned long lastCheckTime = 0;
  static long lastLeftCount = 0;
  static long lastRightCount = 0;
  
  unsigned long currentTime = millis();
  
  // Verificar cada 500ms
  if (currentTime - lastCheckTime >= 500) {
    long leftDelta = encoderLeftCount - lastLeftCount;
    long rightDelta = encoderRightCount - lastRightCount;
    
    // Si un motor está girando más rápido, reducir su corrección
    if (abs(leftDelta) > abs(rightDelta) && abs(leftDelta) > 10) {
      leftMotorCorrection = constrain(leftMotorCorrection - 1, 200, 255);
      rightMotorCorrection = 255;
    } 
    else if (abs(rightDelta) > abs(leftDelta) && abs(rightDelta) > 10) {
      rightMotorCorrection = constrain(rightMotorCorrection - 1, 200, 255);
      leftMotorCorrection = 255;
    }
    
    lastLeftCount = encoderLeftCount;
    lastRightCount = encoderRightCount;
    lastCheckTime = currentTime;
  }
}

long getEncoderLeftCount() {
  return encoderLeftCount;
}

long getEncoderRightCount() {
  return encoderRightCount;
}

void resetEncoders() {
  encoderLeftCount = 0;
  encoderRightCount = 0;
}