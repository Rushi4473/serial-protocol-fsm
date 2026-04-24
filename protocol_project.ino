// ===== CONFIG =====
#define DEVICE_ID 1

// ===== STATES =====
enum State {
  IDLE,
  RUNNING,
  ERROR
};

State currentState = IDLE;

// ===== VARIABLES =====
String packet = "";
bool capturing = false;

int id, cmd, data;

// ===== PRINT STATE =====
void printState() {
  switch (currentState) {
    case IDLE: Serial.println("STATE: IDLE"); break;
    case RUNNING: Serial.println("STATE: RUNNING"); break;
    case ERROR: Serial.println("STATE: ERROR"); break;
  }
}

// ===== CHECKSUM =====
int calculateChecksum(String p) {
  int sum = 0;
  for (int i = 0; i < p.length() - 1; i++) {
    sum += (p.charAt(i) - '0');
  }
  return sum % 10;
}

// ===== PARSE =====
bool parsePacket(String p) {

  if (p.length() != 4) {
    Serial.println("<ERR:LEN>");
    currentState = ERROR;
    printState();
    return false;
  }

  for (int i = 0; i < 4; i++) {
    if (!isDigit(p.charAt(i))) {
      Serial.println("<ERR:CHAR>");
      currentState = ERROR;
      printState();
      return false;
    }
  }

  int receivedChecksum = p.charAt(3) - '0';
  int calculatedChecksum = calculateChecksum(p);

  if (receivedChecksum != calculatedChecksum) {
    Serial.println("<ERR:CHK>");
    currentState = ERROR;
    printState();
    return false;
  }

  id = p.charAt(0) - '0';
  cmd = p.charAt(1) - '0';
  data = p.charAt(2) - '0';

  return true;
}

// ===== EXECUTE =====
void executeCommand() {

  switch (cmd) {
    case 0: currentState = IDLE; break;
    case 1: currentState = RUNNING; break;
    case 2: currentState = ERROR; break;
    default:
      Serial.println("<ERR:CMD>");
      return;
  }

  Serial.println("<ACK>");
  printState();
}

// ===== PACKET DETECTION =====
void detectPacket() {
  while (Serial.available()) {
    char ch = Serial.read();

    if (ch == '<') {
      packet = "";
      capturing = true;
    } else if (ch == '>') {
      capturing = false;
      Serial.print("Data is: ");
      Serial.println(packet);
      if (parsePacket(packet)) {
        executeCommand();
      }
    } else if (capturing) {
      packet += ch;
    }
  }
}

// ===== SETUP =====
void setup() {
  Serial.begin(9600);
  Serial.println("System Ready");
  printState();
}

// ===== LOOP =====
void loop() {
  detectPacket();
}