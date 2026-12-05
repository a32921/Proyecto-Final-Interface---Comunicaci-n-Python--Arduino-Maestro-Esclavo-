// Código para Arduino Uno (Esclavo): recibe "123,456", los separa y responde "123;456"
const int BAUD_RATE = 9600; //Velocidad de comunicacion para intercambio de datos
const char SPLIT_CHAR = ',';
const int DATA_LENGTH = 2;
int data[DATA_LENGTH];
String buffer = "", message_from_serial = "";
bool new_message_from_serial = false;

void setup() {
  Serial.begin(BAUD_RATE);
  delay(100);
  while (Serial.available()) { Serial.read(); }
  Serial.println("Arduino OK");
}

void loop() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    buffer += inChar;
    if (inChar == '\n') {
      message_from_serial = buffer;
      new_message_from_serial = true;
      buffer = "";
      break;
    }
  }

  if (new_message_from_serial) {
    String msg = message_from_serial;
    for (int i = 0; i < DATA_LENGTH; i++) {
      int index = msg.indexOf(SPLIT_CHAR);
      if (index != -1) {
        data[i] = msg.substring(0, index).toInt();
        msg = msg.substring(index + 1);
      } else {
        data[i] = msg.toInt();
      }
    }
    Serial.println(String(data[0]) + ';' + String(data[1]));
    Serial.flush();
    new_message_from_serial = false;
  }
}
