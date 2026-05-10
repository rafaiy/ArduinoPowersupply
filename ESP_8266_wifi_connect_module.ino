#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <ESP8266WiFi.h>
#include <FirebaseClient.h>
#include "ExampleFunctions.h"  // Provides the functions used in the examples.

const char *ssid = "RAR";              // The SSID (name) of the Wi-Fi network you want to connect to
const char *password = "Wajeeha24##";  // The password of the Wi-Fi network

struct BulbData {
  char header = '$';
  bool red;
  bool green;
  bool blue;
  bool yellow;
};

#define Web_API_KEY "AIzaSyBrRiUrTvufyl4sgw0QTV7LC72yqXp2j-4"
#define authDomain "esp-8266-wifi.firebaseapp.com"
#define DATABASE_URL "https://esp-8266-wifi-default-rtdb.asia-southeast1.firebasedatabase.app"
#define projectId "esp-8266-wifi"
#define storageBucket "esp-8266-wifi.firebasestorage.app"
#define messagingSenderId "717477343035"
#define appId "1:717477343035:web:7ba68aca21556ebf6b911e"
#define measurementId "G-LCDNYVSZEB"
#define USER_EMAIL "rafaiy25@gmail.com"
#define USER_PASS "rafaiy24"

BulbData sendModel;

// ------------------------------------------------------------------------------------------
// User function
void processData(AsyncResult &aResult);
void initializeFirebase();
void listWifiNetwork();
void connectToMynetwork();
void maintainAuthentication();
void sendDataToArduino();
void readAsyncData(AsyncResult &aResult);


// Authentication
// UserAuth user_auth("AIzaSyC4Wg3ebltbv19BNyfhnavB2gGAXJY6U2k", "rafaiy25@gmail.com", "pY2ULAGrY7Za1SoP8Ipcm6Yh1Xz1");
UserAuth user_auth(Web_API_KEY, USER_EMAIL, USER_PASS, 3000 /* expire period in seconds (<3600) */);

// Firebase components
FirebaseApp app;
SSL_CLIENT ssl_client;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);
RealtimeDatabase Database;
AsyncResult databaseResult;
AsyncResult ReadDatabaseResult;



// Timer variables for sending data every 10 seconds
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 10000;  // 10 seconds in milliseconds

// Variables to send to the Database
int intValue = 0;
float floatValue = 0.01;
String stringValue = "";
bool isConnected = false;

void setup() {
  listWifiNetwork();
  delay(5000);
  connectToMynetwork();
  delay(5000);
  initializeFirebase();
}

void loop() {

  delay(1000);
  maintainAuthentication();

  // For async call with AsyncResult.
  processData(databaseResult);
  readAsyncData(ReadDatabaseResult);
}

void listWifiNetwork() {
  Serial.begin(115200);
  Serial.println();

  // Scan for Wi-Fi networks
  int numNetworks = WiFi.scanNetworks();
  Serial.print("Scan complete, found ");
  Serial.print(numNetworks);
  Serial.println(" networks");

  if (numNetworks == 0) {
    Serial.println("No networks found");
    return;
  }

  Serial.println("Available networks:");
  for (int i = 0; i < numNetworks; i++) {
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(WiFi.SSID(i));
    Serial.print(" (");
    Serial.print(WiFi.RSSI(i));
    Serial.print("dBm, ");
    Serial.print(WiFi.channel(i));
    Serial.print(" channel, ");
    Serial.print(WiFi.encryptionType(i));
    Serial.println(" encryption)");
  }
}

void connectToMynetwork() {
  WiFi.begin(ssid, password);  // Connect to the network
  Serial.print("Connecting to ");
  Serial.print(ssid);
  Serial.println(" ...");

  int i = 0;
  while (WiFi.status() != WL_CONNECTED) {  // Wait for the Wi-Fi to connect
    delay(1000);
    Serial.print(++i);
    Serial.print(' ');
  }
  Serial.println('\n');
  Serial.println("Connection established!");
  Serial.print("IP address:\t");
  Serial.println(WiFi.localIP());  // Send the IP address of the ESP8266 to the computer
}



// ----------------------------------------------------------------- FIREBASE SETUP -----------------------------------------------------------------

void maintainAuthentication() {
  // Maintain authentication and async tasks
  app.loop();

  // Check if authentication is ready
  if (app.ready()) {
    // Periodic data sending every 10 seconds
    unsigned long currentTime = millis();
    if (currentTime - lastSendTime >= sendInterval) {
      // Update the last send time
      lastSendTime = currentTime;

      // send a string
      stringValue = "value_" + String(currentTime);
      Database.set<String>(aClient, "/test/string", stringValue, processData, "RTDB_Send_String");
      // Database.set<int>(aClient, "/examples/Set/Async1/int", 12345, processData, "setIntTask");

      // send an int
      Database.set<int>(aClient, "/test/int", intValue, processData, "RTDB_Send_Int");
      intValue++;  //increment intValue in every loop

      // send a string
      floatValue = 0.01 + random(0, 100);
      Database.set<float>(aClient, "/test/float", floatValue, processData, "RTDB_Send_Float");

      String message = Database.get<String>(aClient, "/test/RAR");
      Serial.println(message);

      bool bulbStatus = Database.get<bool>(aClient, "/test/bulb");
      Serial.println(bulbStatus);


      bool redBulbstatus = Database.get<bool>(aClient, "/RAR/bulb/red");
      Serial.print("red bulb status::: ");
      Serial.print(redBulbstatus);
      Serial.print(" wrote status::: ");
      sendModel.red = redBulbstatus;
      Serial.print(sendModel.red);
      Serial.println("");
      delay(1000);

      bool greenBulbstatus = Database.get<bool>(aClient, "/RAR/bulb/green");
      Serial.print("green bulb status::: ");
      Serial.print(greenBulbstatus);
      Serial.print(" wrote status::: ");
      sendModel.green = greenBulbstatus;
      Serial.print(sendModel.green);

      Serial.println("");
      delay(1000);

      bool blueBulbstatus = Database.get<bool>(aClient, "/RAR/bulb/blue");
      Serial.print("blue bulb status::: ");
      Serial.print(blueBulbstatus);
      Serial.print(" wrote status::: ");
      sendModel.blue = blueBulbstatus;
      Serial.print(sendModel.blue);
      Serial.println("");
      delay(1000);

      bool yellowBulbstatus = Database.get<bool>(aClient, "/RAR/bulb/yellow");
      Serial.print("yellow bulb status::: ");
      Serial.print(yellowBulbstatus);
      Serial.print(" wrote status::: ");
      sendModel.yellow = yellowBulbstatus;
      Serial.print(sendModel.yellow);
      Serial.println("");
      delay(1000);


      sendDataToArduino();
    }
  }
}

void initializeFirebase() {
  Firebase.printf("Firebase Client v%s\n", FIREBASE_CLIENT_VERSION);

  set_ssl_client_insecure_and_buffer(ssl_client);

  Serial.println("Initializing app...");
  initializeApp(aClient, app, getAuth(user_auth), auth_debug_print, "🔐 authTask");

  // Or intialize the app and wait.
  // initializeApp(aClient, app, getAuth(user_auth), 120 * 1000, auth_debug_print);

  app.getApp<RealtimeDatabase>(Database);

  Database.url(DATABASE_URL);

  delay(1000);

  if (!(isConnected)) {
    Serial.println("Firebase connecting");
  } else {
    Serial.println("Firebase Connected");
  }
}

void processData(AsyncResult &aResult) {
  if (!aResult.isResult())
    return;
  isConnected = true;
  if (aResult.isEvent())
    Firebase.printf("Event task: %s, msg: %s, code: %d\n", aResult.uid().c_str(), aResult.eventLog().message().c_str(), aResult.eventLog().code());

  if (aResult.isDebug())
    Firebase.printf("Debug task: %s, msg: %s\n", aResult.uid().c_str(), aResult.debug().c_str());

  if (aResult.isError())
    Firebase.printf("Error task: %s, msg: %s, code: %d\n", aResult.uid().c_str(), aResult.error().message().c_str(), aResult.error().code());

  if (aResult.available())
    Firebase.printf("task: %s, payload: %s\n", aResult.uid().c_str(), aResult.c_str());
}

void readAsyncData(AsyncResult &aResult) {
}

void sendDataToArduino() {
  Serial.print("red");
  Serial.print(":");
  Serial.print(sendModel.red);
  Serial.println(" ");

  Serial.print("green");
  Serial.print(":");
  Serial.print(sendModel.green);
  Serial.println(" ");

  Serial.print("yellow");
  Serial.print(":");
  Serial.print(sendModel.yellow);
  Serial.println(" ");

  Serial.print("Blue");
  Serial.print(":");
  Serial.print(sendModel.blue);
  Serial.println(" ");


  Serial.println("sending raw model data");

  // Send the raw bytes of the struct
  Serial.write((byte *)&sendModel, sizeof(sendModel));

  delay(2000);  // Send every 2 seconds
  Serial.println("END sending raw model data");
}
