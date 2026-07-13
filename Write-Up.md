## **Project 3 – Digital Security System** 

## **Soft Nexis Technology | Embedded Systems Virtual Internship** 

**Intern:** AHAMED KABEER PH  | Intern ID : SN1001774 

## **Overview** 

I built a security system using an Arduino Uno R3 clone. The system has a 4x4 keypad password lock with LCD feedback and a PIR motion-triggered alarm. 

The digital security system combines two tasks. The first task is the password lock. The second task is the PIR motion alarm 

## **Task 1 – Password Lock** 

## **Description:** 

I used a 4x4 matrix keypad for the password lock. The keypad is connected to a 16x2 LCD. When you enter your 4-digit PIN it is masked as `*` on the LCD. 

You can confirm your PIN by pressing `#` and clear it by pressing `*` . 

If your PIN is correct a blue LED turns on. It says "ACCESS GRANTED" on the LCD. 

If your PIN is wrong a red LED flashes three times. It says "ACCESS DENIED" on the LCD. 

## **Issue Faced:** 

The Arduino Uno R3 clone I used has a hardware problem. The digital pin 13 is always HIGH. Cannot be turned off. 

This was a problem because the red LED was connected to pin 13. So it could not be turned off. Flashed. 

## **Solution:** 

I moved the LED to pin A4. I updated the code to work with the pin. 

This fixed the problem. The red LED could be turned on and off normally. 

## **Task 2 – PIR Motion Alarm** 

## **Description:** 

The PIR sensor detects motion when the system is armed. 

When motion is detected, a buzzer. It says "! INTRUDER !" on the LCD. 

You can disarm the system by entering your PIN within a certain time. 

If you do not enter your PIN the system disarms automatically after 10 seconds. `*` You can. Disarm the system by pressing . 

## **Issue Faced:** 

The PIR sensor and the buzzer were connected to pins A4 and A5. 

I had already used pin A4 for the red LED in Task 1. 

So I had to move the LED back to pin 13. 

This was a problem because pin 13 is always HIGH and the red LED cannot be turned off. 

## **Solution:** 

I left the LED on pin 13. The red LED stays on all the time. Cannot flash. 

The buzzer and the LCD still work normally. 

So the system still works even though the red LED does not flash. 

## **How PIR Sensors Work** 

A PIR sensor detects motion by sensing changes in radiation. 

It does not send out any signal. It just detects the radiation emitted by bodies. The sensor has a lens that splits the field of view into multiple zones. When a person moves across these zones the infrared level changes rapidly. This change triggers the sensor to send a signal. 

The sensor also has two potentiometers to adjust its sensitivity and hold-time. It needs some time to warm up after it is turned on. 

## **Real-world example:** 

Automatic lighting systems use the PIR mechanism. 

The lights turn on when someone enters the room and turn off after some time if no one is moving. 

This is similar to the alarm system in this project. 

## **Known Limitations** 

- The pin 13 on the Arduino Uno R3 clone is always HIGH. 

I avoided using this pin for outputs whenever possible. 

I used it as an indicator in Task 2. 

- The password is stored in plaintext, in the code. 

This is because it was required by the project scope. 

The digital security system has some limitations. 

It still works normally. 

The digital security system is an example of how to use a PIR sensor and a keypad to create a secure system. 

The digital security system can be used in real-world applications. 

