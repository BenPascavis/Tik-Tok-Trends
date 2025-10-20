#ifndef HASHTAG__H__
#define HASHTAG__H__
#include <iostream>
#include <string>

class hashtag{
    public:
    hashtag(std::string text, int count, long views); //constructor
    //member functions
    std::string getText() const;
    int getCount() const;
    long getViews() const;
//operator override
    bool operator<(const hashtag& other) const noexcept {
        if (count != other.count) {
            return count < other.count;
        }
        if (views != other.views) {
            return views < other.views;
        }
        return text > other.text;
    }
    bool operator==(const hashtag& other) const noexcept {
        return text == other.text && 
               count == other.count && 
               views == other.views;
    }

    private: //member functions
    std::string text;
    int count;
    long views;

};

struct HashtagComparator { //comparator for sorting
    bool operator()(const hashtag& a, const hashtag& b) const noexcept {
        return a < b;
    }
};

#endif