String data;

int L1=6;
int L2=7;
int EnL=5;
int SpeedL=0;

int R1=8;
int R2=9;
int EnR=10;
int SpeedR=0;

int Speed;
void setup() {  
  pinMode(L1,OUTPUT);
  pinMode(L2,OUTPUT);
  pinMode(EnL,OUTPUT);
  
  pinMode(R1,OUTPUT);
  pinMode(R2,OUTPUT);
  pinMode(EnR,OUTPUT);
    Serial.begin(9600);
}

void loop() {
if(Serial.available()>0)
   {     
      char data= Serial.read(); 
      switch(data)
      {
        case 'F': forward();break; 
        case 'B': backward();break;
        case 'L': hleft();break; 
        case 'R': hright();break;
        case 'G': sleft();break; 
        case 'I': sright();break;
        case 'H': bleft();break;
        case 'J': bright();break;
        case 'S': standby();break;

        
        case '1': Speed=25;break; 
        case '2': Speed=50;break; 
        case '3': Speed=75;break; 
        case '4': Speed=100;break; 
        case '5': Speed=125;break; 
        case '6': Speed=150;break; 
        case '7': Speed=175;break; 
        case '8': Speed=200;break; 
        case '9': Speed=225;break;
        case 'q': Speed=255;break; 

        
        default : break;
      }
   }
  analogWrite(EnL,Speed);
  analogWrite(EnR,Speed);
}

void standby(){
    digitalWrite(L1,0);
    digitalWrite(L2,0);
    digitalWrite(R1,0);
    digitalWrite(R2,0);
}

void forward(){
    digitalWrite(L1,1);
    digitalWrite(L2,0);
    digitalWrite(R1,0);
    digitalWrite(R2,1);
}

void bleft(){
    digitalWrite(L1,0);
    digitalWrite(L2,0);
    digitalWrite(R1,1);
    digitalWrite(R2,0);
}

void bright(){
    digitalWrite(L1,0);
    digitalWrite(L2,1);
    digitalWrite(R1,0);
    digitalWrite(R2,0);
}


void hleft(){
    digitalWrite(L1,0);
    digitalWrite(L2,1);
    digitalWrite(R1,0);
    digitalWrite(R2,1);
}

void hright(){
    digitalWrite(L1,1);
    digitalWrite(L2,0);
    digitalWrite(R1,1);
    digitalWrite(R2,0);
}

void sleft(){
    digitalWrite(L1,0);
    digitalWrite(L2,0);
    digitalWrite(R1,0);
    digitalWrite(R2,1);
}

void sright(){
    digitalWrite(L1,1);
    digitalWrite(L2,0);
    digitalWrite(R1,0);
    digitalWrite(R2,0);
}

void backward(){
    digitalWrite(L1,0);
    digitalWrite(L2,1);
    digitalWrite(R1,1);
    digitalWrite(R2,0);
}
