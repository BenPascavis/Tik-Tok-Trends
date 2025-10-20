#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <algorithm>
#include <cctype>
#include "hashtag.h"
#include "sound.h"

void hashtags(const std::string& text, std::vector<std::string>& hashtags) { //optimized function (no regex) to create a vector of hashtags
    const char* ptr = text.data();
    const char* end = ptr + text.size();
    while ((ptr = std::find(ptr, end, '#')) != end) {
        ++ptr;
        const char* start = ptr;
        while (ptr < end) {
            unsigned char c = *ptr;
            if (isalnum(c) || c == '_' || c >= 0x80) {
                ++ptr;
            } else {
                break;
            }
        }
        if (ptr > start) {
            hashtags.emplace_back(start, ptr - start);
        }
    }
}
//the following 3 functions extract strings from the input json
std::string extractNumberField(const std::string& line, const std::string& key) {
    std::size_t pos = line.find(key);
    if (pos == std::string::npos) return "";
    pos += key.size();
    while (pos < line.size() && !isdigit(line[pos])) pos++;
    std::size_t end = pos;
    while (end < line.size() && isdigit(line[end])) end++;
    return line.substr(pos, end - pos);
}

std::string extractQuotedField(const std::string& line, const std::string& key) {
    std::size_t pos = line.find(key);
    if (pos == std::string::npos) return "";
    pos = line.find('"', pos + key.size());
    if (pos == std::string::npos) return "";
    std::size_t end = line.find('"', pos + 1);
    if (end == std::string::npos) return "";
    return line.substr(pos + 1, end - pos - 1);
}

std::string extractSubsection(const std::string& line, const std::string& key) {
    std::size_t start = line.find(key);
    if (start == std::string::npos) return "";
    start = line.find("{", start);
    if (start == std::string::npos) return "";
    int braceCount = 1;
    std::size_t end = start + 1;
    while (end < line.size() && braceCount > 0) {
        if (line[end] == '{') braceCount++;
        else if (line[end] == '}') braceCount--;
        ++end;
    }
    return line.substr(start, end - start);
}

void hashtagCommand( //function to add hashtags to the map
    const std::vector<std::string>& hashtagVector, 
    long views,
    long long id,
    const std::string& webVideoUrl,
    const std::string& coverUrl,
    std::unordered_map<std::string, 
        std::pair<int, 
        std::pair<long, 
        std::vector<std::tuple<long, long, std::string, std::string>>>>>& hashtagData)
{
    for(std::vector<std::string>::const_iterator it = hashtagVector.begin(); 
        it != hashtagVector.end(); ++it) 
    {
        std::pair<int, std::pair<long, std::vector<std::tuple<long, long, std::string, std::string>>>>& entry = 
            hashtagData[*it];
        entry.first++; //add and iterate each hashtag in the map
        entry.second.first += views;
        
        entry.second.second.push_back(
            std::make_tuple(views, id, coverUrl, webVideoUrl)); //store necessary elements
        
        std::sort(entry.second.second.begin(), entry.second.second.end(), //sort
            [](const std::tuple<long, long, std::string, std::string>& a, 
               const std::tuple<long, long, std::string, std::string>& b) {
                if (std::get<0>(a) != std::get<0>(b)) {
                    return std::get<0>(a) > std::get<0>(b);
                }
                return std::get<1>(a) < std::get<1>(b);
            });
        
        if (entry.second.second.size() > 3) {
            entry.second.second.resize(3);
        }
    }
}

void hashtagProcess(
    const std::unordered_map<std::string,  //creates priority_queue and output to the specified file
        std::pair<int, 
        std::pair<long, 
        std::vector<std::tuple<long, long, std::string, std::string>>>>>& hashtagData,
    std::ofstream& output)
{
    std::priority_queue<hashtag, std::vector<hashtag>, HashtagComparator> pq;
    
    for(std::unordered_map<std::string, 
        std::pair<int, 
        std::pair<long, 
        std::vector<std::tuple<long, long, std::string, std::string>>>>>::const_iterator entry = hashtagData.begin();
        entry != hashtagData.end(); ++entry) 
    {
        pq.push(hashtag(entry->first, entry->second.first, entry->second.second.first)); //add hashtag to the queue
    }
//output with the specified characteristics
    output << "trending hashtags:\n\n";
    
    for(int i = 0; i < 20 && !pq.empty(); ++i) {
        hashtag top = pq.top();
        pq.pop();
        
        std::unordered_map<std::string, 
            std::pair<int, 
            std::pair<long, 
            std::vector<std::tuple<long, long, std::string, std::string>>>>>::const_iterator it = 
            hashtagData.find(top.getText());
        
        output << "========================\n"
               << "#" << top.getText() << "\n"
               << "used " << top.getCount() << " times\n"
               << top.getViews() << " views\n\n";
        
        const std::vector<std::tuple<long, long, std::string, std::string>>& videos = 
            it->second.second.second;
        for(size_t j = 0; j < 3 && j < videos.size(); ++j) {
            output << "cover url: " << std::get<2>(videos[j]) << "\n"
                   << "web video url: " << std::get<3>(videos[j]) << "\n";
        }
        output << "========================\n";
    }
}

void soundCommand( //create and add elements to sound map
    const std::string& soundName,
    long musicID,
    long id,
    int views,
    const std::string& authorName,
    const std::string& coverUrl,
    const std::string& webVideoUrl,
    std::unordered_map<long, std::tuple<std::string, std::string, int, long, 
        std::vector<std::tuple<long, long, std::string, std::string>>>>& soundData)
{
    std::unordered_map<long, std::tuple<std::string, std::string, int, long, 
        std::vector<std::tuple<long, long, std::string, std::string>>>>::iterator it = 
        soundData.find(musicID);
    
    if (it == soundData.end()) {
        // New sound entry
        std::vector<std::tuple<long, long, std::string, std::string>> videos;
        videos.push_back(std::make_tuple(views, id, coverUrl, webVideoUrl));
        soundData[musicID] = std::make_tuple(authorName, soundName, 1, views, videos);
    } else {
        // Existing sound
        std::get<2>(it->second)++; // Increment count
        std::get<3>(it->second) += views; // Sum total views
        
        // Add video info
        std::get<4>(it->second).push_back(std::make_tuple(views, id, coverUrl, webVideoUrl));
        
        // Sort by views (descending) then by ID (descending)
        std::sort(std::get<4>(it->second).begin(), std::get<4>(it->second).end(),
            [](const std::tuple<long, long, std::string, std::string>& a, 
               const std::tuple<long, long, std::string, std::string>& b) {
                return (std::get<0>(a) > std::get<0>(b)) || 
                       (std::get<0>(a) == std::get<0>(b) && std::get<1>(a) > std::get<1>(b));
            });
        
        // Keep only top 3 videos
        if (std::get<4>(it->second).size() > 3) {
            std::get<4>(it->second).resize(3);
        }
    }
}

void soundProcess(
    const std::unordered_map<long, std::tuple<std::string, std::string, int, long,
        std::vector<std::tuple<long, long, std::string, std::string>>>>& soundData,
    std::ofstream& output)
{
    // Create priority queue for sounds
    std::priority_queue<sound, std::vector<sound>, SoundComparator> pq;
    
    // Populate queue
    for (std::unordered_map<long, std::tuple<std::string, std::string, int, long,
        std::vector<std::tuple<long, long, std::string, std::string>>>>::const_iterator it = 
        soundData.begin(); it != soundData.end(); ++it) 
    {
        pq.push(sound(it->first, std::get<2>(it->second), std::get<3>(it->second), 0));
    }

    output << "trending sounds:\n\n";
    
    // output with the specified characteristics
    for (int i = 0; i < 20 && !pq.empty(); ++i) {
        sound top = pq.top();
        pq.pop();
        
        std::unordered_map<long, std::tuple<std::string, std::string, int, long,
            std::vector<std::tuple<long, long, std::string, std::string>>>>::const_iterator dataIt = 
            soundData.find(top.getName());
        
        output << "========================\n"
               << std::get<1>(dataIt->second) << "\n"
               << top.getViews() << " views\n"
               << std::get<0>(dataIt->second) << "\n"
               << "music id: " << top.getName() << "\n\n";
        
        // Output top 3 videos
        const std::vector<std::tuple<long, long, std::string, std::string>>& videos = 
            std::get<4>(dataIt->second);
        for (size_t j = 0; j < 3 && j < videos.size(); ++j) {
            output << "cover url: " << std::get<2>(videos[j]) << "\n"
                   << "web video url: " << std::get<3>(videos[j]) << "\n";
        }
        output << "========================\n";
    }
}

void separate(std::ifstream& input, std::string& command, std::ofstream& output) {
    //helper variables
    std::string line;
    std::vector<std::string> hashtagVector;
    std::string text;
    std::string videoMeta;
    std::string musicMeta;
    std::string idStr;
    std::string viewsStr;
    std::string musicIDStr;
    std::unordered_map<std::string, std::pair<int, std::pair<long, std::vector<std::tuple<long, long, std::string, std::string>>>>> hashtagData; 
    std::unordered_map<long, std::tuple<std::string, std::string, int, long, std::vector<std::tuple<long, long, std::string, std::string>>>> soundData;
    while (std::getline(input, line)) {
        hashtagVector.clear(); //clear the hashtag vector
        if(command == "hashtag"){
            //extracts strings necessary for hashtag comand
            text = extractQuotedField(line, "\"text\":");
            hashtags(text, hashtagVector);
            videoMeta = extractSubsection(line, "\"videoMeta\"");
            viewsStr = extractNumberField(line, "\"playCount\":");
            idStr = extractQuotedField(line, "\"id\":");
            int views = 0;
            if (!viewsStr.empty()) {
                views = std::stoi(viewsStr);
            }
            long long id1 = 0;
            if (!idStr.empty()) {
                id1 = std::stoll(idStr);
            }
            hashtagCommand(
                hashtagVector, 
                views,
                id1,
                extractQuotedField(line, "\"webVideoUrl\":"), 
                extractQuotedField(videoMeta, "\"coverUrl\":"), 
                hashtagData
            );
        }
        if(command == "sound"){
            //extracts data for sound command
            musicMeta = extractSubsection(line, "\"musicMeta\"");
            musicIDStr = extractQuotedField(musicMeta, "\"musicId\":");
            idStr = extractQuotedField(line, "\"id\":");
            viewsStr = extractNumberField(line, "\"playCount\":");
            videoMeta = extractSubsection(line, "\"videoMeta\"");
            long id = 0;
            if (!idStr.empty()) {
                id = std::stol(idStr);
            }
            long musicID = 0;
            if (!musicIDStr.empty()) {
                musicID = std::stol(musicIDStr);
            }
            int views = 0;
            if (!viewsStr.empty()) {
                views = std::stoi(viewsStr);
            }
            soundCommand(extractQuotedField(musicMeta, "\"musicName\":"), musicID, id, views, extractQuotedField(musicMeta, "\"musicAuthor\":"), extractQuotedField(videoMeta, "\"coverUrl\":"), extractQuotedField(line, "\"webVideoUrl\":"), soundData);
        }
    }
    //process the specified command
    if(command == "hashtag"){
        hashtagProcess(hashtagData, output);
    } else if(command == "sound"){
        soundProcess(soundData, output);
    }
}

int main(int argc, char* argv[]) {
    //error checking and add provided inputs to variables
    if(argc != 4){
        std::cerr << "not enough argumnets" << std::endl;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "INPUT FAILED" << std::endl;
        return 1;
    }
    std::ofstream output(argv[2]);
    std::string command = argv[3];
    separate(input, command, output); //call function
    //close input and output files
    input.close();
    output.close();
}
