/*
 * Project littleFS Testing
 * Author: Bob Glicksman and Jim Schrempp
 * Date: 12/18/2026
 *
 * Description: Demonstrates using the LittleFS file system on a Particle
 * Photon 2. Two cloud functions and one cloud variable are exposed:
 *
 *   putData(data)  - writes the passed string to /usr/data.txt
 *   getData()      - reads /usr/data.txt back and stores it in the "data" variable
 *   data           - cloud variable holding the most recently retrieved data
 *
 * The file operations themselves live in the reusable fileStore.h/.cpp pair.
 *
 * Try it from the Particle CLI:
 *   particle call <device> putData "hello littleFS"
 *   particle call <device> getData
 *   particle get <device> data
 * 
 * Vibe coded in 5 minutes with DeepSeek v4.1 Flash using this prompt:
 * create an app that demonstrates using the littleFS file 
 * system on a Particle.io Photon 2. the app should have 
 * particle cloud functions to put data in a file and to 
 * retrieve it. There should be a cloud variable that holds 
 * the data after it is retrieved. The application should 
 * be simple. The littleFS functions should be included 
 * from separate .cpp and .h files so that they can 
 * easily be used in another project.
 */

// Include Particle Device OS APIs
#include "Particle.h"

#include "fileStore.h"

// Let Device OS manage the connection to the Particle Cloud
SYSTEM_MODE(AUTOMATIC);

// Run the application and system concurrently in separate threads
SYSTEM_THREAD(ENABLED);

// Show system, cloud connectivity, and application logs over USB
// View logs with CLI using 'particle serial monitor --follow'
SerialLogHandler logHandler(LOG_LEVEL_INFO);

// File lives under /usr, which Device OS creates on the LittleFS volume.
static const char* DATA_FILE = "/usr/data.txt";

// Holds the data after it has been retrieved from the file.
String retrievedData;

// Cloud function: store the passed string in the file.
int putData(String data) {
  if (fileStore::write(DATA_FILE, data)) {
    Log.info("putData: wrote %u bytes to %s", data.length(), DATA_FILE);
    return data.length();
  }

  Log.error("putData: failed to write %s", DATA_FILE);
  return -1;
}

// Cloud function: read the file back into the cloud variable.
int getData(String extra) {
  String data;
  if (fileStore::read(DATA_FILE, data)) {
    retrievedData = data;
    Log.info("getData: read %u bytes from %s", data.length(), DATA_FILE);
    return data.length();
  }

  retrievedData = "";
  Log.error("getData: failed to read %s", DATA_FILE);
  return -1;
}

// setup() runs once, when the device is first turned on
void setup() {
  Particle.function("putData", putData);
  Particle.function("getData", getData);
  Particle.variable("data", retrievedData);
}

// loop() runs over and over again, as quickly as it can execute.
void loop() {
  // All work is driven by the cloud functions above, so there is nothing to do
  // here. Keep the loop empty and non-blocking.
}
