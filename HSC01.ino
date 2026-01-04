const int TRIG_PIN = 9;   //ultrasonic sensor trigger
const int ECHO_PIN = 10;  //ultrasonic sensor echo
const int MOTOR_PIN = 6;  //transistor base

const int MIN_DIST = 10;   //distance (cm) for max vibration
const int MAX_DIST = 100;  //distance (cm) for min vibration
const int MAX_PWM = 215;   //safety limit: 25, which is 85% of 255 (this protects the 3V motor)

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  //quick double buzz as a start up test
  buzz(150); delay(100); buzz(150);
  Serial.println("HSC-01 is ready!");
}

void loop() {
  long duration, distance;
  
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); //send 10 microsecond pulse
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  duration = pulseIn(ECHO_PIN, HIGH); //read echo time
  distance = (duration * 0.0343) / 2; //convert it to cm

  int motorIntensity = 0;

  //filter out data (0cm often means error, >150cm is too far)
  if (distance > 0 && distance < 150) {
    
    //check if object is within range (10cm-100cm), then map the distance to the intensity
    if (distance <= MAX_DIST) {
      motorIntensity = map(distance, MIN_DIST, MAX_DIST, MAX_PWM, 0);
      
      //make sure we never go below 0 or above MAX_PWM
      motorIntensity = constrain(motorIntensity, 0, MAX_PWM);
    }
  }

  analogWrite(MOTOR_PIN, motorIntensity);

  //debugging and testing
  Serial.print("Dist: ");
  Serial.print(distance);
  Serial.print(" cm | Motor PWM: ");
  Serial.println(motorIntensity);

  delay(60); 
}

//start up buzz helper function
void buzz(int duration) {
  analogWrite(MOTOR_PIN, 150);
  delay(duration);
  analogWrite(MOTOR_PIN, 0);
}
