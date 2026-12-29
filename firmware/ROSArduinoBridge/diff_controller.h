/* Functions and type-defs for PID control.

   Taken mostly from Mike Ferguson's ArbotiX code which lives at:
   
   http://vanadium-ros-pkg.googlecode.com/svn/trunk/arbotix/
*/

/* PID setpoint info For a Motor */
typedef struct {
  double TargetTicksPerFrame;    // target speed in ticks per frame
  long Encoder;                  // encoder count
  long PrevEnc;                  // last encoder count

  /*
  * Using previous input (PrevInput) instead of PrevError to avoid derivative kick,
  * see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-derivative-kick/
  */
  int PrevInput;                // last input
  //int PrevErr;                   // last error

  /*
  * Using integrated term (ITerm) instead of integrated error (Ierror),
  * to allow tuning changes,
  * see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-tuning-changes/
  */
  //int Ierror;
  int ITerm;                    //integrated term

  long output;                    // last motor setting
}
SetPointInfo;

SetPointInfo leftPID, rightPID;

/* PID Parameters */
int Kp = 20;
int Kd = 12;
int Ki = 0;
int Ko = 50;

unsigned char moving = 0; // is the base in motion?

/*
* Initialize PID variables to zero to prevent startup spikes
* when turning PID on to start moving
* In particular, assign both Encoder and PrevEnc the current encoder value
* See http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-initialization/
* Note that the assumption here is that PID is only turned on
* when going from stop to moving, that's why we can init everything on zero.
*/
void resetPID(){
   leftPID.TargetTicksPerFrame = 0.0;
   leftPID.Encoder = readEncoder(LEFT);
   leftPID.PrevEnc = leftPID.Encoder;
   leftPID.output = 0;
   leftPID.PrevInput = 0;
   leftPID.ITerm = 0;

   rightPID.TargetTicksPerFrame = 0.0;
   rightPID.Encoder = readEncoder(RIGHT);
   rightPID.PrevEnc = rightPID.Encoder;
   rightPID.output = 0;
   rightPID.PrevInput = 0;
   rightPID.ITerm = 0;
}

/* PID routine to compute the next motor commands */
void doPID(SetPointInfo * p) {
  long Perror;
  long output;
  int input;

  //Perror = p->TargetTicksPerFrame - (p->Encoder - p->PrevEnc);
  input = p->Encoder - p->PrevEnc;
  Perror = p->TargetTicksPerFrame - input;


  /*
  * Avoid derivative kick and allow tuning changes,
  * see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-derivative-kick/
  * see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-tuning-changes/
  */
  //output = (Kp * Perror + Kd * (Perror - p->PrevErr) + Ki * p->Ierror) / Ko;
  // p->PrevErr = Perror;
  output = (Kp * Perror - Kd * (input - p->PrevInput) + p->ITerm) / Ko;
  p->PrevEnc = p->Encoder;

  output += p->output;
  // Accumulate Integral error *or* Limit output.
  // Stop accumulating when output saturates
  if (output >= MAX_PWM)
    output = MAX_PWM;
  else if (output <= -MAX_PWM)
    output = -MAX_PWM;
  else
  /*
  * allow turning changes, see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-tuning-changes/
  */
    p->ITerm += Ki * Perror;

  p->output = output;
  p->PrevInput = input;
}

#ifdef NO_ENCODERS

/* Wheel speed at PWM 255, in rad/s. CALIBRATE: count wheel turns at full speed. */
#define MAX_WHEEL_SPEED 20.0
/* Lowest PWM that turns the wheels with the robot on the floor. CALIBRATE. */
#define MIN_PWM 90
/* Same as enc_counts_per_rev in ros2_control.xacro. Any value works, there is no real encoder. */
#define COUNTS_PER_REV 6000

extern long estimated_enc_pos[2];

/* Target ticks per frame to PWM: a straight line from MIN_PWM to MAX_PWM. */
int ticksToPWM(double ticks) {
  const double maxTicks = MAX_WHEEL_SPEED * COUNTS_PER_REV / (2 * PI) / PID_RATE;
  if (ticks == 0) return 0;
  double pwm = MIN_PWM + (MAX_PWM - MIN_PWM) * min(fabs(ticks) / maxTicks, 1.0);
  return ticks > 0 ? pwm : -pwm;
}

/* Advance the estimated count by the commanded speed over dt milliseconds.
   The remainder keeps the fractions of a tick, so no drift builds up. */
void estimateEncoder(int i, long target, unsigned long dt) {
  static long remainder[2] = {0L, 0L};
  remainder[i] += target * PID_RATE * (long)dt;
  estimated_enc_pos[i] += remainder[i] / 1000;
  remainder[i] %= 1000;
}

/* Open loop version: no PID, there is nothing to measure the real speed with. */
void updatePID() {
  static unsigned long lastUpdate = 0;
  unsigned long now = millis();
  unsigned long dt = now - lastUpdate;
  lastUpdate = now;
  if (!moving) return;

  estimateEncoder(LEFT, leftPID.TargetTicksPerFrame, dt);
  estimateEncoder(RIGHT, rightPID.TargetTicksPerFrame, dt);
  setMotorSpeeds(ticksToPWM(leftPID.TargetTicksPerFrame), ticksToPWM(rightPID.TargetTicksPerFrame));
}

#else

/* Read the encoder values and call the PID routine */
void updatePID() {
  /* Read the encoders */
  leftPID.Encoder = readEncoder(LEFT);
  rightPID.Encoder = readEncoder(RIGHT);
  
  /* If we're not moving there is nothing more to do */
  if (!moving){
    /*
    * Reset PIDs once, to prevent startup spikes,
    * see http://brettbeauregard.com/blog/2011/04/improving-the-beginner%E2%80%99s-pid-initialization/
    * PrevInput is considered a good proxy to detect
    * whether reset has already happened
    */
    if (leftPID.PrevInput != 0 || rightPID.PrevInput != 0) resetPID();
    return;
  }

  /* Compute PID update for each motor */
  doPID(&rightPID);
  doPID(&leftPID);

  /* Set the motor speeds accordingly */
  setMotorSpeeds(leftPID.output, rightPID.output);
  /*Serial.print("DEBUG: PID Command Speeds -> LEFT: ");
  Serial.print(leftPID.output);
  Serial.print(" | RIGHT: ");
  Serial.println(rightPID.output);*/
}

#endif
