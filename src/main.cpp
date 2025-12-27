#include <iostream>
#include <string>
#include <unordered_map>
#include <fstream>

#include <curl/curl.h>          // libcurl for HTTP requests
#include <nlohmann/json.hpp>    // JSON parsing

using namespace std;
using json = nlohmann::json;

/* 
   Callback function used by libcurl.
   It appends incoming HTTP response data into a std::string.
*/
size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t totalSize = size * nmemb;
    string* response = static_cast<string*>(userp);
    response->append(static_cast<char*>(contents), totalSize);
    return totalSize;
}

/* 
 Stores statistics for a single problem tag. 
*/

struct TopicStats {
    int attempts = 0;   // Total submissions
    int accepted = 0;   // Successful submissions (verdict == OK)
};

int main() {
    /*  USER INPUT  */
    string handle;
    cout << "Enter Codeforces handle: ";
    cin >> handle;

    /* FETCH DATA FROM CODEFORCES API */
    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Curl initialization failed\n";
        return 1;
    }

    string response;
    string url = "https://codeforces.com/api/user.status?handle=" + handle;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        cerr << "HTTP request failed\n";
        return 1;
    }

    /*  PARSE JSON RESPONSE  */
    json j = json::parse(response);

    // Map: topic tag -> statistics
    unordered_map<string, TopicStats> stats;

    auto submissions = j["result"];

    for (auto& sub : submissions) {
        // Skip malformed submissions
        if (!sub.contains("problem") || !sub.contains("verdict")) continue;

        string verdict = sub["verdict"];
        auto& problem = sub["problem"];

        // Skip problems without tags
        if (!problem.contains("tags")) continue;

        // Update stats for each tag
        for (auto& tag : problem["tags"]) {
            string topic = tag.get<string>();
            stats[topic].attempts++;

            if (verdict == "OK") {
                stats[topic].accepted++;
            }
        }
    }

    /*  CONSOLE OUTPUT  */
    cout << "\n===== TOPIC ANALYSIS =====\n";

    for (auto& [topic, s] : stats) {
        double accuracy = (s.attempts == 0)
                            ? 0.0
                            : (100.0 * s.accepted / s.attempts);

        cout << topic
             << " | Attempts: " << s.attempts
             << " | Accepted: " << s.accepted
             << " | Accuracy: " << accuracy << "%\n";
    }

    /*  WRITE RESULTS TO JSON FILE  */
    json output;
    output["handle"] = handle;
    output["topics"] = json::array();

    for (auto& [topic, s] : stats) {
        double accuracy = (s.attempts == 0)
                            ? 0.0
                            : (100.0 * s.accepted / s.attempts);

        output["topics"].push_back({
            {"tag", topic},
            {"attempts", s.attempts},
            {"accepted", s.accepted},
            {"accuracy", accuracy}
        });
    }

    ofstream file("results.json");
    file << output.dump(2);  // print with indentation
    file.close();

    return 0;
}
