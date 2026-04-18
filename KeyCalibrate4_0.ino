#include <Bluepad32.h>
int LED_BUILTIN = 2;
int PL1 = 35;
int PL2 = 32;
int PP1 = 14;
int PP2 = 12;
int ZP1 = 26;
int ZP2 = 27;
int ZL1 = 33;
int ZL2 = 25;
int predbutton;
bool debugmode = true;  // вывод в монитор порта отключен по умолчанию
const int MaxSpeed = 256;
bool DirectionFlag = true;

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

// This callback gets called any time a new gamepad is connected.
// Up to 4 gamepads can be connected at the same time.
void onConnectedController(ControllerPtr ctl) {
  bool foundEmptySlot = false;
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      Serial.printf("CALLBACK: Controller is connected, index=%d\n", i);
      // Additionally, you can get certain gamepad properties like:
      // Model, VID, PID, BTAddr, flags, etc.
      ControllerProperties properties = ctl->getProperties();
      Serial.printf("Controller model: %s, VID=0x%04x, PID=0x%04x\n", ctl->getModelName().c_str(), properties.vendor_id,
                    properties.product_id);
      myControllers[i] = ctl;
      foundEmptySlot = true;
      break;
    }
  }
  if (!foundEmptySlot) {
    Serial.println("CALLBACK: Controller connected, but could not found empty slot");
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  bool foundController = false;

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
      myControllers[i] = nullptr;
      foundController = true;
      break;
    }
  }

  if (!foundController) {
    Serial.println("CALLBACK: Controller disconnected, but not found in myControllers");
  }
}

void OnLed(int Button, int KeyKode, int LedPort) {
  if ((Button & KeyKode) == KeyKode) {
    digitalWrite(LedPort, HIGH);
  }
  if ((Button & KeyKode) == 0) {
    digitalWrite(LedPort, LOW);
  }
}

void dumpGamepad(ControllerPtr ctl) {

  int DjoY = ctl->axisY();      // Получаем координату Y джойстика
  int button = ctl->buttons();  // Читаем состояние кнопо
  int DjoX = ctl->axisX();
  int DjoY1 = ctl->axisRY();
  int DjoX1 = ctl->axisRX();

  if (debugmode) {
    Serial.printf(
      "idx=%d, dpad: 0x%02x, buttons: 0x%04x, axis L: %4d, %4d, axis R: %4d, %4d, brake: %4d, throttle: %4d, "
      "misc: 0x%02x, gyro x:%6d y:%6d z:%6d, accel x:%6d y:%6d z:%6d\n",
      ctl->index(),        // Controller Index
      ctl->dpad(),         // D-pad
      button,              // bitmask of pressed buttons
      DjoX,                // (-511 - 512) left X Axis
      DjoY,                // (-511 - 512) left Y axis
      DjoX1,               // (-511 - 512) right X axis
      DjoY1,               // (-511 - 512) right Y axis
      ctl->brake(),        // (0 - 1023): brake button
      ctl->throttle(),     // (0 - 1023): throttle (AKA gas) button
      ctl->miscButtons(),  // bitmask of pressed "misc" buttons
      ctl->gyroX(),        // Gyro X
      ctl->gyroY(),        // Gyro Y
      ctl->gyroZ(),        // Gyro Z
      ctl->accelX(),       // Accelerometer X
      ctl->accelY(),       // Accelerometer Y
      ctl->accelZ()        // Accelerometer Z
    );


    //analogWrite(*, map(constrain(Djo*, *, 512), *, 512, 0, 255)); - пример джойстика вверх
    //analogWrite(*, map(constrain(Djo*, -511, *), -511, *, 255, 0)); - пример джойстика вниз

    //ВПЕРЁД

    /*analogWrite(PL2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  if (map(constrain(DjoY, -511, -21), -511, -21, 255, 0) > 0) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    digitalWrite(LED_BUILTIN, LOW);
  }*/
    // digitalWrite(LED_BUILTIN, HIGH);
    // digitalWrite(LED_BUILTIN, LOW);
    /*Serial.println(map(constrain(DjoY, -511, -21), -511, -21, 255, 0));

  analogWrite(PL1, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(PL1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));
  analogWrite(PP2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(PP1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));
  analogWrite(ZP1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));
  analogWrite(ZP2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(ZL1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));
  analogWrite(ZL2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));*/

    /*if (DjoY > 10; DjoY < 10) {         // Если ось Y сильно смещена вниз
        digitalWrite(LED_BUILTIN, HIGH);  // Активируем компонент (например, зажигаем светодиод)
      } else {
        digitalWrite(LED_BUILTIN, LOW);  // Отключаем компонент (например, гасим светодиод)
      }
      if (map(constrain(DjoY, -511, -21), -511, -21, 255, 0) > 0) {
        digitalWrite(LED_BUILTIN, HIGH);
      } else {
        digitalWrite(LED_BUILTIN, LOW);
      }*/
    // digitalWrite(LED_BUILTIN, HIGH);
    // digitalWrite(LED_BUILTIN, LOW);

    //if (map(constrain(DjoY, -511, -21), -511, -21, 255, 0)) {
    Serial.println(map(constrain(DjoY, -511, -21), -511, -21, 255, 0));

    analogWrite(LED_BUILTIN, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
    if (abs(DjoY)>20) {digitalWrite(19,HIGH);}
      
    else {digitalWrite(19,LOW);}
    //analogWrite(LED_BUILTIN, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));
    //analogWrite(LED_BUILTIN, map(constrain(DjoX, -511, -21), -511, -21, 255, 0));
    //analogWrite(LED_BUILTIN, map(constrain(DjoX, 14, 512), 14, 512, 0, 255));

    /*analogWrite(PP2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(PP1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));

  analogWrite(ZP2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(ZP1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));

  analogWrite(ZL2, map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
  analogWrite(ZL1, map(constrain(DjoY, 14, 512), 14, 512, 0, 255));*/

    // Остальные части вашей логики остаются прежними...
    //}
  }

  //ВЛЕВО ПО ГОРИЗОНТАЛИ
  /*if (map(constrain(DjoY, -511, -21), -511, -21, 255, 0) > 0) {
  digitalWrite(LED_BUILTIN, HIGH);
} else {
  digitalWrite(LED_BUILTIN, LOW);
}
// digitalWrite(LED_BUILTIN, HIGH);
// digitalWrite(LED_BUILTIN, LOW);
Serial.println(map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
analogWrite(PL1, map(constrain(DjoX, -511, -21), -511, -21, 255, 0));

analogWrite(ZL2, map(constrain(DjoX, -511, -21), -511, -21, 255, 0));

//ВПРАВО ПО ГОРИЗОНТАЛИ
if (map(constrain(DjoY, -511, -21), -511, -21, 255, 0) > 0) {
  digitalWrite(LED_BUILTIN, HIGH);
} else {
  digitalWrite(LED_BUILTIN, LOW);
}*/
  // digitalWrite(LED_BUILTIN, HIGH);
  // digitalWrite(LED_BUILTIN, LOW);
  /*Serial.println(map(constrain(DjoY, -511, -21), -511, -21, 255, 0));
analogWrite(PP1, map(constrain(DjoX, 14, 512), 14, 512, 0, 255));

analogWrite(ZP2, map(constrain(DjoX, 14, 512), 14, 512, 0, 255));*/

  OnLed(button, 2, LED_BUILTIN);
  OnLed(button, 4, LED_BUILTIN);

  if (button == 0 & (predbutton == 9)) {
    debugmode = !debugmode;
  }

  predbutton = button;  //всегда последнее
}

void dumpMouse(ControllerPtr ctl) {
  Serial.printf("idx=%d, buttons: 0x%04x, scrollWheel=0x%04x, delta X: %4d, delta Y: %4d\n",
                ctl->index(),        // Controller Index
                ctl->buttons(),      // bitmask of pressed buttons
                ctl->scrollWheel(),  // Scroll Wheel
                ctl->deltaX(),       // (-511 - 512) left X Axis
                ctl->deltaY()        // (-511 - 512) left Y axis
  );
}

void processControllers() {
  for (auto myController : myControllers) {
    if (myController && myController->isConnected() && myController->hasData()) {
      if (myController->isGamepad()) {
        //processGamepad(myController);
        dumpGamepad(myController);
      } else {
        Serial.println("Unsupported controller");
      }
    }
  }
}

// Arduino setup function. Runs in CPU 1
void setup() {
    pinMode(LED_BUILTIN, LOW);
  /*pinMode(PP1, LOW);
    pinMode(PP2, LOW);
    pinMode(PL1, LOW);
    pinMode(PL2, LOW);
    pinMode(ZL1, LOW);
    pinMode(ZL2, LOW);
    pinMode(ZP1, LOW);
    pinMode(ZP2, LOW);*/

  Serial.begin(115200);
  Serial.printf("Firmware: %s\n", BP32.firmwareVersion());
  const uint8_t* addr = BP32.localBdAddress();
  Serial.printf("BD Addr: %2X:%2X:%2X:%2X:%2X:%2X\n", addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);

  // Setup the Bluepad32 callbacks
  BP32.setup(&onConnectedController, &onDisconnectedController);

  // "forgetBluetoothKeys()" should be called when the user performs
  // a "device factory reset", or similar.
  // Calling "forgetBluetoothKeys" in setup() just as an example.
  // Forgetting Bluetooth keys prevents "paired" gamepads to reconnect.
  // But it might also fix some connection / re-connection issues.
  //BP32.forgetBluetoothKeys();

  // Enables mouse / touchpad support for gamepads that support them.
  // When enabled, controllers like DualSense and DualShock4 generate two connected devices:
  // - First one: the gamepad
  // - Second one, which is a "virtual device", is a mouse.
  // By default, it is disabled.
  BP32.enableVirtualDevice(false);

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(PP1, OUTPUT);
  pinMode(PP2, OUTPUT);
  pinMode(PL1, OUTPUT);
  pinMode(PL2, OUTPUT);
  pinMode(ZL1, OUTPUT);
  pinMode(ZL2, OUTPUT);
  pinMode(ZP1, OUTPUT);
  pinMode(ZP2, OUTPUT);
  pinMode(19, OUTPUT);
  /*//pinMode(led_pin_vistrel, OUTPUT);
  //pinMode(led_pin_vlevo2, OUTPUT);
  //pinMode(led_pin_vpravo2, OUTPUT);
  //pinMode(led_pin_vistrel2, OUTPUT);*/
}

// Arduino loop function. Runs in CPU 1.
void loop() {
  // This call fetches all the controllers' data.
  // Call this function in your main loop.
  bool dataUpdated = BP32.update();
  if (dataUpdated)
    processControllers();

  // The main loop must have some kind of "yield to lower priority task" event.
  // Otherwise, the watchdog will get triggered.
  // If your main loop doesn't have one, just add a simple `vTaskDelay(1)`.
  // Detailed info here:
  // https://stackoverflow.com/questions/66278271/task-watchdog-got-triggered-the-tasks-did-not-reset-the-watchdog-in-time

  //     vTaskDelay(1);
}