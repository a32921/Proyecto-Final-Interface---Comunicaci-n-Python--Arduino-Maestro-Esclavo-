// Pines de placa arduino
const int pin_MQ2 = A0;          // Sensor de gas/humo MQ-2
const int pin_Fotoresistor = A2; // Fotoresistor
const int Led = 4;               // LED en pin digital 4
const int Buzzer = 7;            // Buzzer en pin digital 7

// Parámetros de comunicación serial
const int BAUD_RATE = 9600;
const char SPLIT_CHAR = ',';
const int DATA_LENGTH = 2;       // Recibe 2 comandos desde Python: forzar Led. forzar Buzzer
int data[DATA_LENGTH] = {0, 0};

// Variables para lectura de sensores y buffer serial
int MQ2 = 0;
int Fotoresistor = 0;
String buffer = "";
String message_from_serial = "";
bool new_message_from_serial = false;

void setup() {
  Serial.begin(BAUD_RATE);
  delay(100);
  
  // Limpia el buffer inicial
  while (Serial.available()) { Serial.read(); }
  
  pinMode(Led, OUTPUT);
  digitalWrite(Led, LOW);
  
  pinMode(Buzzer, OUTPUT);
  digitalWrite(Buzzer, LOW);
  
  // Mensaje inicial para confirmar conexión con Python
  Serial.println("Arduino OK");
}

void loop() {
  // 1. Lectura continua de los sensores
  MQ2 = analogRead(pin_MQ2);
  delay(10); // Estabilización del conversor analógico
  Fotoresistor = analogRead(pin_Fotoresistor);

  // 2. Revisar si llegó un mensaje nuevo desde Python (ej. "0,0\n" o "1,1\n")
  serialEvent();
  
  if (new_message_from_serial) {
    split_values(message_from_serial);
    
    // Enviar respuesta a Python en formato "MQ2;Fotoresistor"
    String respuesta = String(MQ2) + ";" + String(Fotoresistor);
    Serial.println(respuesta);
    Serial.flush();
    
    new_message_from_serial = false;
  }

  // 3. Lógica de control (combina comandos manuales de Python + tu seguridad automática)
  bool forzar_led = (data[0] == 1);
  bool forzar_buzzer = (data[1] == 1);

  if (MQ2 > 200) {
    // Alarma automática por gas detectado
    digitalWrite(Buzzer, HIGH);
    
    if (Fotoresistor < 150) {
      digitalWrite(Led, HIGH);
    } else {
      if (forzar_led == true) {
        digitalWrite(Led, HIGH);
      } else {
        digitalWrite(Led, LOW);
      }
    }
  } else {
    // Sin fuga de gas: obedece si Python pidió activarlos manualmente, si no, los apaga
    if (forzar_buzzer == true) {
      digitalWrite(Buzzer, HIGH);
    } else {
      digitalWrite(Buzzer, LOW);
    }

    if (forzar_led == true) {
      digitalWrite(Led, HIGH);
    } else {
      digitalWrite(Led, LOW);
    }
  }
}

void serialEvent() {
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
}

void split_values(String msg) {
  for (int i = 0; i < DATA_LENGTH; i++) {
    int index = msg.indexOf(SPLIT_CHAR);
    if (index != -1) {
      data[i] = msg.substring(0, index).toInt();
      msg = msg.substring(index + 1);
    } else {
      data[i] = msg.toInt();
    }
  }
}
