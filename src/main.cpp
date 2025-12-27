#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <fstream>


using namespace std;
using json = nlohmann::json;

size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t totalSize = size * nmemb;
    string* s = static_cast<string*>(userp);
    s->append(static_cast<char*>(contents), totalSize);
    return totalSize;
}
struct TopicStats {
    int attempts = 0;
    int accepted = 0;
};

int main() {
    string handle;
    cout << "Enter Codeforces handle: ";
    cin >> handle;

    CURL* curl = curl_easy_init();
    if (!curl) {
        cerr << "Curl init failed\n";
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
        cerr << "Curl error\n";
        return 1;
    }

    // Parse JSON
    json j = json::parse(response);
    unordered_map<string, TopicStats> stats;
auto submissions = j["result"];
for (auto& sub : submissions) {
    if (!sub.contains("problem") || !sub.contains("verdict")) continue;

    string verdict = sub["verdict"];

    auto& problem = sub["problem"];
    if (!problem.contains("tags")) continue;

    for (auto& tag : problem["tags"]) {
        string t = tag.get<string>();
        stats[t].attempts++;

        if (verdict == "OK") {
            stats[t].accepted++;
        }
    }
}
cout << "\n===== TOPIC ANALYSIS =====\n";

for (auto& [topic, s] : stats) {
    double acc = (s.attempts == 0) ? 0.0
                 : (100.0 * s.accepted / s.attempts);

    cout << topic
         << " | Attempts: " << s.attempts
         << " | Accepted: " << s.accepted
         << " | Accuracy: " << acc << "%\n";
  }
  json output;
output["handle"] = handle;
output["topics"] = json::array();

for (auto& [topic, s] : stats) {
    double acc = (s.attempts == 0) ? 0.0
                 : (100.0 * s.accepted / s.attempts);

    output["topics"].push_back({
        {"tag", topic},
        {"attempts", s.attempts},
        {"accepted", s.accepted},
        {"accuracy", acc}
    });
}

ofstream file("results.json");
file << output.dump(2);
file.close();


}

//     if (j["status"] != "OK") {
//         cout << "Invalid handle\n";
//         return 0;
//     }

//     auto user = j["result"][0];

//     cout << "\n===== USER INFO =====\n";
//     cout << "Handle: " << user["handle"] << endl;
//     cout << "Name: " << user["firstName"] << " " << user["lastName"] << endl;
//     cout << "Rating: " << user["rating"] << endl;
//     cout << "Rank: " << user["rank"] << endl;
//     cout << "Max Rating: " << user["maxRating"] << endl;
// }
