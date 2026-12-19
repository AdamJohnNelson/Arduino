enum class cmdEnum
{
  

};

int CmdInt;

void setup() 
{
  Serial.begin(9600);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
}

void loop() 
{
  if (Serial.available() > 0) 
  {
    // Read until newline character
    String command = Serial.readStringUntil('\n');
    CmdInt = command.toInt();
    Serial.println(CmdInt);
    command.trim(); // Remove any \r or whitespace

    switch (CmdInt)
    {
      case 111:
        digitalWrite(11, HIGH);
        break;
      case 112:
        digitalWrite(11, LOW);
        break;
      case 121:
        digitalWrite(12, HIGH);
        break;
      case 122:
        digitalWrite(12, LOW);
        break;

    }
    
  }
}
