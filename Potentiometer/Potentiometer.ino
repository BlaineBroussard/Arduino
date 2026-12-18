#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int numpadPins[] = { 14, 15, 16, 17, 18, 19,8,9};
int numpadRows[] = {14, 15, 16, 17};
int numpadCols[] = {18, 19, 8, 9};
const byte ROWS = 4; 
const byte COLS = 4; 
char currentDisplay[5] = "0000";  
bool keyWasPressed[ROWS][COLS] = {false};
char hexaKeys[ROWS][COLS] = {
  {'D', 'C', 'B', 'A'},
  {'#', '9', '6', '3'},
  {'0', '8', '5', '2'},
  {'*', '7', '4', '1'}
};
byte digits[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};
int displayPins[] = {13,12,11,10};
int segmentPins[] = {1,2,3,4,5,6,7};
char enteredNums[10] = "";
bool isNumberInArray(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return true; // Number found
        }
    }
    return false; // Number not found after checking all elements
}

 void setup() {

  int numNumPins = sizeof(numpadPins) / sizeof(numpadPins[0]);
  for(int i = 0;  i < numNumPins; i++){
    if(isNumberInArray(numpadRows, 4, numpadPins[i])){
        pinMode(numpadPins[i], OUTPUT); 
        digitalWrite(numpadRows[i], HIGH);
    } else {
       pinMode(numpadPins[i], INPUT_PULLUP); 
 
    }
  }
  int numDisplayPins =  sizeof(displayPins) / sizeof(displayPins[0]);
  for(int i = 0;  i < numDisplayPins; i++){
    pinMode(displayPins[i], OUTPUT);
      digitalWrite(displayPins[i], HIGH);
  }
  int numSegmentPins = sizeof(segmentPins) / sizeof(segmentPins[0]);
  for(int i = 0;  i < numSegmentPins; i++){
    pinMode(segmentPins[i], OUTPUT);
    digitalWrite(segmentPins[i], LOW);
  }

}

void recieveNumpadInput() {
  for (int row = 0; row < ROWS; row++) {
    digitalWrite(numpadRows[row], LOW);

    for (int col = 0; col < COLS; col++) {
      bool keyPressed = (digitalRead(numpadCols[col]) == LOW);

      // Only act if key is pressed now but wasn't before
      if (keyPressed && !keyWasPressed[row][col]) {
        int len = strlen(enteredNums);
  
        enteredNums[len] = hexaKeys[row][col];
        enteredNums[len + 1] = '\0';
        

    
      }

      // Update previous state
      keyWasPressed[row][col] = keyPressed;
    }

    digitalWrite(numpadRows[row], HIGH);
  }
}

void createRandomNumber(char enteredNums[]) {
  int len = strlen(enteredNums);
  if (len < 4){  enteredNums[0] = '\0'; return;} // not enough input

  int dice = enteredNums[0] - '0'; 
  int value = (enteredNums[2] - '0') * 10 + (enteredNums[3] - '0');
  int total = 0;
  for (int i = 0; i < dice; i++) {
    int roll = random(1, value + 1);
    total = total + roll;
 
  }
  char four_digit_str[5];
  sprintf(four_digit_str, "%04d", total);



  sprintf(currentDisplay, "%04d", total);
  
  enteredNums[0] = '\0';
}

void displayDigit(int digit, int position){
  for (int i = 0; i < 7; i++) {
    digitalWrite(segmentPins[i], LOW); // Turn off all segments
  }
  for (int i = 0; i < 4; i++) {
    digitalWrite(displayPins[i], HIGH); // Turn off all digits
  }
  digitalWrite(displayPins[position], LOW);

  for (int s = 0; s < 7; s++) {
    bool on = digits[digit][s];
    digitalWrite(segmentPins[s], on ? HIGH : LOW);
  }
  delay(5);


    

}

void displayNumber(const char* number) {

  for (int pos = 0; pos < 4; pos++) {
    int digit = number[pos] - '0';
    displayDigit(digit, pos);
  }
}

void loop() {
  recieveNumpadInput();
  int len = strlen(enteredNums);
  if(enteredNums[len - 1] == '#'){
      createRandomNumber(enteredNums);
  }
  displayNumber(currentDisplay);
 
}
