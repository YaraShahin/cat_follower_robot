/* *************************************************************
   Encoder driver function definitions - by James Nugen
   ************************************************************ */
   
   
#ifdef ARDUINO_ENC_COUNTER
  //below can be changed, but should be PORTD pins; 
  //otherwise additional changes in the code are required
  #define LEFT_ENC_PIN_A PD3  //pin 3
  #define LEFT_ENC_PIN_B PD2  //pin 2
  
  //below can be changed, but should be PORTC pins
  #define RIGHT_ENC_PIN_A PC5  //pin A5
  #define RIGHT_ENC_PIN_B PC4   //pin A4
#endif
   
long readEncoder(int i);
void resetEncoder(int i);
void resetEncoders();

