  char mess[6];
  int count = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(13, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
 if(Serial.available())
 {
  char c = Serial.read();
  if(c != '\0')
  {
    mess[count] = c;
    ++count;
  } else if (c == '\0')
  {
    mess[count] = c;
    Serial.println(mess);
    count = 0;
  }
 }
}
