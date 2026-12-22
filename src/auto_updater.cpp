#include "auto_updater.h"
#include "config.h"
#include "led_controller.h"
#include <Update.h>

AutoUpdater::AutoUpdater() : updateAvailable(false), lastUpdateCheck(0), ledController(nullptr) {
}

void AutoUpdater::begin(const char* githubRepo, const char* currentVersion, unsigned long checkInterval, LEDController* ledCtrl) {
    githubUpdateUrl = String("https://api.github.com/repos/") + githubRepo + "/releases/latest";
    this->currentVersion = currentVersion;
    updateCheckInterval = checkInterval;
    ledController = ledCtrl;
    
    Serial.println("Auto-updater initialized:");
    Serial.println("GitHub URL: " + githubUpdateUrl);
    Serial.println("Current Version: " + this->currentVersion);
}

bool AutoUpdater::isCheckDue() const {
    return WiFi.status() == WL_CONNECTED &&
           (lastUpdateCheck == 0 || millis() - lastUpdateCheck >= updateCheckInterval);
}

void AutoUpdater::checkForUpdates() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("AUTO UPDATE DEBUG: WiFi not connected, skipping update check");
        return;
    }
    
    Serial.printf("AUTO UPDATE DEBUG: Checking %s\n", githubUpdateUrl.c_str());
    lastUpdateCheck = millis();
    updateAvailable = false;
    downloadUrl = "";
    
    WiFiClientSecure client;
    client.setInsecure(); // Skip SSL certificate verification for GitHub API
    
    HTTPClient http;
    http.useHTTP10(true); // No chunked encoding, so the JSON can be parsed from the stream
    if (!http.begin(client, githubUpdateUrl)) {
        Serial.println("AUTO UPDATE DEBUG: Failed to begin HTTP client");
        return;
    }
    
    http.setUserAgent("qlockthree-ESP32");
    http.setTimeout(15000); // 15 second timeout
    
    int httpCode = http.GET();
    if (httpCode != HTTP_CODE_OK) {
        Serial.printf("AUTO UPDATE DEBUG: HTTP request failed: %d %s\n", httpCode, http.errorToString(httpCode).c_str());
        http.end();
        return;
    }
    
    // A release description is 15 KB and more, growing with every board. Keep only the
    // fields we need instead of loading all of it into RAM.
    JsonDocument filter;
    filter["tag_name"] = true;
    filter["assets"][0]["name"] = true;
    filter["assets"][0]["browser_download_url"] = true;
    
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));
    http.end();
    
    if (error) {
        Serial.printf("AUTO UPDATE DEBUG: Failed to parse JSON response: %s\n", error.c_str());
        return;
    }
    
    latestVersion = doc["tag_name"] | "";
    if (latestVersion.startsWith("v")) {
        latestVersion = latestVersion.substring(1);
    }
    Serial.printf("Current version: %s, latest version: %s\n", currentVersion.c_str(), latestVersion.c_str());
    
    if (latestVersion.length() == 0 || compareVersions(currentVersion, latestVersion) != "outdated") {
        return;
    }
    
    // Each board has its own firmware file in the release
    const String firmwareName = "qlockthree-" QLOCK_BOARD "-" + latestVersion + ".bin";
    for (JsonObject asset : doc["assets"].as<JsonArray>()) {
        if (firmwareName == (asset["name"] | "")) {
            downloadUrl = asset["browser_download_url"] | "";
            break;
        }
    }
    
    updateAvailable = downloadUrl.length() > 0;
    if (updateAvailable) {
        Serial.println("Update available: " + downloadUrl);
    } else {
        Serial.println("Release has no firmware for this board: " + firmwareName);
    }
}

bool AutoUpdater::performUpdate() {
    if (!updateAvailable || downloadUrl.length() == 0) {
        Serial.println("No update available");
        return false;
    }
    
    return downloadAndInstallUpdate(downloadUrl);
}

bool AutoUpdater::downloadAndInstallUpdate(String url) {
    if (url.length() == 0) {
        Serial.println("No download URL available");
        return false;
    }
    
    Serial.println("Starting firmware update from: " + url);
    
    WiFiClientSecure client;
    client.setInsecure(); // Skip SSL certificate verification for GitHub downloads
    
    HTTPClient http;
    http.begin(client, url);
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS); // Handle GitHub redirects
    http.setUserAgent("qlockthree-ESP32");
    http.setTimeout(30000); // 30 second timeout
    
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
        int contentLength = http.getSize();
        
        if (contentLength > 0) {
            bool canBegin = Update.begin(contentLength);
            
            if (canBegin) {
                WiFiClient* client = http.getStreamPtr();
                
                Serial.println("Starting update...");
                size_t written = Update.writeStream(*client);
                
                if (written == contentLength) {
                    Serial.println("Update successful!");
                } else {
                    Serial.printf("Update failed. Expected %d bytes, got %d bytes\n", contentLength, written);
                }
                
                if (Update.end()) {
                    if (Update.isFinished()) {
                        Serial.println("Update finished. Showing success feedback...");
                        showUpdateSuccessFeedback();
                        Serial.println("Restarting...");
                        ESP.restart();
                        return true;
                    } else {
                        Serial.println("Update not finished");
                    }
                } else {
                    Serial.printf("Update error: %s\n", Update.errorString());
                }
            } else {
                Serial.println("Not enough space for update");
            }
        } else {
            Serial.println("Content length is 0");
        }
    } else {
        Serial.printf("HTTP GET failed with code: %d\n", httpCode);
    }
    
    http.end();
    return false;
}

String AutoUpdater::compareVersions(String current, String latest) {
    // Simple version comparison (assumes semantic versioning: x.y.z)
    // Returns "outdated", "current", or "newer"
    
    if (current == latest) return "current";
    
    // Parse version numbers
    int currentParts[3] = {0, 0, 0};
    int latestParts[3] = {0, 0, 0};
    
    // Parse current version
    int partIndex = 0;
    String temp = "";
    for (int i = 0; i <= current.length() && partIndex < 3; i++) {
        if (i == current.length() || current.charAt(i) == '.') {
            currentParts[partIndex++] = temp.toInt();
            temp = "";
        } else {
            temp += current.charAt(i);
        }
    }
    
    // Parse latest version
    partIndex = 0;
    temp = "";
    for (int i = 0; i <= latest.length() && partIndex < 3; i++) {
        if (i == latest.length() || latest.charAt(i) == '.') {
            latestParts[partIndex++] = temp.toInt();
            temp = "";
        } else {
            temp += latest.charAt(i);
        }
    }
    
    // Compare versions
    for (int i = 0; i < 3; i++) {
        if (latestParts[i] > currentParts[i]) return "outdated";
        if (latestParts[i] < currentParts[i]) return "newer";
    }
    
    return "current";
}

void AutoUpdater::showUpdateSuccessFeedback() {
    if (!ledController) {
        Serial.println("UPDATE SUCCESS: No LED controller available for feedback");
        delay(2000); // Just wait if no LED controller
        return;
    }
    
    Serial.println("UPDATE SUCCESS: Setting LED controller to flash green for successful update");
    
    // Use the existing LED controller status system for green flashing
    ledController->setUpdateStatusLED(3); // State 3 = green flashing on success
    
    // Wait for the flash sequence to complete (3 flashes * 800ms each = ~2.5 seconds)
    delay(2500);
    
    Serial.println("UPDATE SUCCESS: Green flash sequence complete");
}
