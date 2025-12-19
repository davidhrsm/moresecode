const int redledPin = 9;
const int greenledPin = 10;
const int buzzerPin = 8;
const int buttonPin = 5;

bool last_button_state = LOW;

bool letter_decoded = false;
bool word_decoded = false;


void setPins() {
  pinMode(redledPin, OUTPUT);
  pinMode(greenledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}


struct morseLetter{
  const char* code;
  char letter;
};

morseLetter morseTable[] = {
  {".-", 'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..", 'D'},
  {".", 'E'}, {"..-.", 'F'}, {"--.", 'G'}, {"....", 'H'},
  {"..", 'I'}, {".---", 'J'}, {"-.-", 'K'}, {".-..", 'L'},
  {"--", 'M'}, {"-.", 'N'}, {"---", 'O'}, {".--.", 'P'},
  {"--.-", 'Q'}, {".-.", 'R'}, {"...", 'S'}, {"-", 'T'},
  {"..-", 'U'}, {"...-", 'V'}, {".--", 'W'}, {"-..-", 'X'},
  {"-.--", 'Y'}, {"--..", 'Z'}
};

String input;

bool gefunden = false;

void decode(){
  gefunden = false;
  for(int i = 0; i < 26; i++)  {
    if(input.equals(morseTable[i].code)){
      Serial.print(morseTable[i].letter);
      gefunden = true;
      break;
    }
  }
if (gefunden == false){
digitalWrite(redledPin, HIGH);
delay(500);
digitalWrite(redledPin, LOW);
}
else{ 
digitalWrite(greenledPin, HIGH);
delay(200);
digitalWrite(greenledPin, LOW);
}
}

unsigned long startzeit;
unsigned  long time;
unsigned  long last_button_time;
unsigned  long pause;

void code_input(){
  if(digitalRead(buttonPin) == LOW && last_button_state == HIGH){
    startzeit = millis();
    digitalWrite(buzzerPin, HIGH);
    last_button_state = !last_button_state;
    letter_decoded = false;
    word_decoded = false;

  }
  if(digitalRead(buttonPin) == HIGH && last_button_state == LOW){
  time = millis() - startzeit;
  last_button_time = millis();
  digitalWrite(buzzerPin, LOW);
  last_button_state = !last_button_state;
  delay(50);

    if(time < 300 ){
      input += ".";
    }
    else{
      input += "-";
    }
  }
}


void setup() {
Serial.begin(9600);
setPins();

}

void loop() {
code_input();

pause = millis() - last_button_time;
if(pause >= 500 && letter_decoded == false && input.length() > 0){
  decode();
  input = "";
  letter_decoded = true;
}

if(pause >= 1500 && word_decoded == false){
  Serial.print(" ");
  input = "";
  word_decoded = true;
}

}
