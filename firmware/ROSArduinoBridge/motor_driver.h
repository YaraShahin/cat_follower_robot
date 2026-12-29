/***************************************************************
   Motor driver function definitions - by James Nugen
   *************************************************************/

#ifdef CYTRON_YARA_MOTOR_DRIVER
  #define RIGHT_MOTOR_DIR 10
  #define LEFT_MOTOR_DIR  8
  #define RIGHT_MOTOR_PWM  11
  #define LEFT_MOTOR_PWM   9
#endif

#ifdef L298N_ENABLE_PWM_MOTOR_DRIVER
  #define LEFT_MOTOR_ENABLE    5   // ENA
  #define LEFT_MOTOR_FORWARD   7   // IN1
  #define LEFT_MOTOR_BACKWARD  8   // IN2
  #define RIGHT_MOTOR_ENABLE   6   // ENB
  #define RIGHT_MOTOR_FORWARD  9   // IN3
  #define RIGHT_MOTOR_BACKWARD 10  // IN4
#endif

void initMotorController();
void setMotorSpeed(int i, int spd);
void setMotorSpeeds(int leftSpeed, int rightSpeed);
