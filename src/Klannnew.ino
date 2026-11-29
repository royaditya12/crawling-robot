#include <AFMotor.h>
#include<SoftwareSerial.h>

AF_DCMotor MotorFR(1);   // 1st motor
AF_DCMotor MotorBL(4);   // 2nd motor

SoftwareSerial BT(10,11);

int valSpeed = 255;    // Default motor speed

void setup() {
    Serial.begin(9600);
    BT.begin(9600);
    MotorFR.setSpeed(valSpeed); //setting the initial speed of motors
    MotorBL.setSpeed(valSpeed);
    MotorFR.run(RELEASE);       //keep the motors initially in stop state
    MotorBL.run(RELEASE);
}

void loop() {
    while (BT.available()) {  //To check if any command has been paased
        char command = BT.read(); // Read command from serial
        Serial.println(command);

        switch(command) {
            case 'F':   // Move forward
                SetSpeed(valSpeed);
                MotorFR.run(FORWARD);
                MotorBL.run(FORWARD);
                break;

            case 'B':   // Move backward
                SetSpeed(valSpeed);
                MotorFR.run(BACKWARD);
                MotorBL.run(BACKWARD);
                break;

            case 'R':   // Turn right
                SetSpeed(valSpeed);
                MotorFR.run(BACKWARD);
                MotorBL.run(FORWARD);
                break;

            case 'L':   // Turn left
                SetSpeed(valSpeed);
                MotorFR.run(FORWARD);
                MotorBL.run(BACKWARD);
                break;

            case 'S':   // Stop all motors
                MotorFR.run(RELEASE);
                MotorBL.run(RELEASE);
                break;

            // Set motor speed using single characters (0-9)
            case '0': SetSpeed(0); break;
            case '1': SetSpeed(25); break;
            case '2': SetSpeed(50); break;
            case '3': SetSpeed(75); break;
            case '4': SetSpeed(100); break;
            case '5': SetSpeed(125); break;
            case '6': SetSpeed(150); break;
            case '7': SetSpeed(175); break;
            case '8': SetSpeed(200); break;
            case '9': SetSpeed(255); break;
            delay(20);
        }
    }
}

// Function to update motor speed
void SetSpeed(int val) {
    valSpeed = val;
    MotorFR.setSpeed(val);
    MotorBL.setSpeed(val);
}
                  