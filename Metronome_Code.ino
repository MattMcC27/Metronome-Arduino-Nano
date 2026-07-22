int vCur;
int vPrev;

//chosen range of Metronome Beats per Minute
int max = 200.0;
int min = 40.0;

int delayer;
int bpm;
//digitl location
int digitloc = 1;
int d;
unsigned long lastmillisblink = 0;
unsigned long lastmillisbeep = 0;
int beeping = false;

//Array for segments 7 segment display for numbers 0-9
int arr[10][7] = {
  { 1, 1, 1, 1, 1, 1, 0 },
  { 0, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 0, 1, 1, 0, 1 },
  { 1, 1, 1, 1, 0, 0, 1 },
  { 0, 1, 1, 0, 0, 1, 1 },
  { 1, 0, 1, 1, 0, 1, 1 },
  { 1, 0, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 1, 0, 1, 1 }
};
;
bool locker = false;
unsigned long lastdelock = 0;
int vDif = 0;
int lastmove = 0;

void setup() {

  pinMode(2, OUTPUT);
  pinMode(A1, INPUT);
  //Digits
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  //Segments
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);

  Serial.begin(9600);
}
//get lcd screen
void loop() {
  // put your main code here, to run repeatedly:

  vCur = analogRead(A1);
  vDif = vCur - vPrev;
  if ((millis() - lastdelock > 2000) && (millis() - lastmove > 200)) {
    locker = true;
  }
  if (((vDif > 100) || (vDif < -100)) && locker == true) {
    locker = false;
    lastdelock = millis();
  }
  if (((vDif > 30) || (vDif < -30))) {
    lastmove = millis();
  }
  if (((vDif > 10) || (vDif < -10)) && locker == false) {
    calculate();
    vPrev = vCur;
    Serial.println(bpm);
  }
  beep();
  blink();

  
}
// JUST TURN INTO DOUBLE ARRAY
int* lightcon(int digit, int number) {


  if (digit == 1) {
    d = bpm % 10;
  }

  else if (digit == 2) {
    d = (bpm / 10) % 10;
  } else if (digit == 3) {
    d = (bpm / 100) % 10;
  }
  // [A, B, C, D, E, F, G

  return arr[d];
}

void calculate() {
  bpm = (((max - min) * (vCur / 1023.0) + min));
  delayer = (int)(60000.0 / bpm);
}

void blink() {

  if (millis() - lastmillisblink >= 10) {

    //Disable Last
    if (digitloc == 1) {
      digitalWrite(5, LOW);
    }

    else {
      digitalWrite(digitloc + 1, LOW);
    }

    for (int i = 0; i <= 6; i++) {

      digitalWrite(i + 6, HIGH);
    }

    //Enable Next
    digitalWrite(digitloc + 2, HIGH);

    for (int i = 0; i <= 6; i++) {
      if (lightcon(digitloc, bpm)[i] == 1) {
        digitalWrite(i + 6, LOW);
      } else {
        digitalWrite(i + 6, HIGH);
      }
    }

    digitloc++;

    if (digitloc >= 4) {
      digitloc = 1;
    }

    lastmillisblink = millis();
  }
}

void beep() {

  if (beeping == false && (millis() - lastmillisbeep >= delayer)) {
    digitalWrite(2, HIGH);
    lastmillisbeep = millis();
    beeping = true;
  } else if ((millis() - lastmillisbeep >= 40) && beeping) {
    digitalWrite(2, LOW);
    beeping = false;
  }
}
