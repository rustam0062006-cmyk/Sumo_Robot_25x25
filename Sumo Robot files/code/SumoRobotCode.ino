#include <NewPing.h>

#define OLDINGA_VAQT  100
#define CHAPGA_VAQT  180
#define ONGA_VAQT    180
#define ORQAGA_VAQT  350

int trigPin2 = 10; //right ultrasonik
int echoPin2 = 11;
int dist2 = 0;
int trigPin1 = A4; //forward ultrasonik
int echoPin1 = A5;
int dist1 = 0;
int trigPin3 = A0; //left ultrasonik
int echoPin3 = A1;
int dist3 = 0;
int distance = 50;

static int state = 0, state1 = 0, state2 = 0, state3 = 0;
static int raqib_oldinda = 0, raqib_chapda = 0, raqib_onda = 0;
bool vaqt_keldi = 0, raqib_orqada = 1;
unsigned long last;

NewPing sonar1(trigPin1, echoPin1, distance);
NewPing sonar2(trigPin2, echoPin2, distance);
NewPing sonar3(trigPin3, echoPin3, distance);

void forward() {
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  digitalWrite(4, HIGH);
  digitalWrite(7, LOW);
  analogWrite(5, 255);
  analogWrite(6, 255);
}
void left() {
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  digitalWrite(4, LOW);
  digitalWrite(7, HIGH);
  analogWrite(5, 255);
  analogWrite(6, 255);
}
void right  () {
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, HIGH);
  digitalWrite(7, LOW);
  analogWrite(5, 255);
  analogWrite(6, 255);
}
void setup() {
  // Serial.begin(9600);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(trigPin3, OUTPUT);
  pinMode(echoPin3, INPUT);
  pinMode(13, OUTPUT);
}
void loop() {
  dist1 = sonar1.ping_cm();
  dist2 = sonar2.ping_cm();
  dist3 = sonar3.ping_cm();
  if (millis() - last > 5000) {
    vaqt_keldi = 1;
  }
  if (dist1 > 0 && dist1 < 50 ) {
    state1 ++;
  } else {
    state1 = 0;
  }
  if (state1 >= 2) {
    raqib_oldinda = 1;
    digitalWrite(13, HIGH);
  } else {
    raqib_oldinda = 0;
    digitalWrite(13, LOW);
  }
  if (raqib_oldinda == 0) {
    if (dist2 > 0 && dist2 < 50 ) {
      state2 ++;
    } else {
      state2 = 0;
    }
    if (state2 >= 2) {
      raqib_onda = 1;
      state = 0;
      digitalWrite(13, HIGH);
    } else {
      raqib_onda = 0;
      digitalWrite(13, LOW);
    }
  }
  if (raqib_oldinda == 0 && raqib_onda == 0) {
    if (dist3 > 0 && dist3 < 50 ) {
      state3 ++;
    } else {
      state3 = 0;
    }
    if (state3 >= 2) {
      raqib_chapda = 1;
      state = 1;
      digitalWrite(13, HIGH);
    } else {
      raqib_chapda = 0;
      digitalWrite(13, LOW);
    }
  }
  if (vaqt_keldi == 1 && raqib_oldinda == 1) {
    forward();
    raqib_orqada = 0;
    delay(OLDINGA_VAQT);
  } else if (vaqt_keldi == 1 && raqib_oldinda == 0 &&
             raqib_onda == 1) {
    right();
    delay(ONGA_VAQT);
    forward();
    raqib_orqada = 0;
    delay(OLDINGA_VAQT);
  } else if (vaqt_keldi == 1 && raqib_oldinda == 0 &&
             raqib_onda == 0 && raqib_chapda == 1) {
    left();
    delay(CHAPGA_VAQT);
    forward();
    raqib_orqada = 0;
    delay(OLDINGA_VAQT);
  } else if (vaqt_keldi == 1 && raqib_oldinda == 0 &&
             raqib_onda == 0 && raqib_chapda == 0 &&
             raqib_orqada == 1) {
    left();
    delay(ORQAGA_VAQT);
    forward();
    raqib_orqada = 0;
    delay(OLDINGA_VAQT);
  }
  else if (vaqt_keldi == 1 && raqib_oldinda == 0) {
    left();
  }
  // Serial.println(dist1);
}
