#ifndef SOUND__H__
#define SOUND__H__

#include <iostream>
#include <string>

class sound{
    public:
    sound(long name, int count, long views, int id); //constructor
    //member functions
    long getName() const;
    long getViews() const;
    int getCount() const;
    int getID() const;
//operator override
    bool operator<(const sound& other) const noexcept {
        return (views != other.views) ? (views < other.views) 
                                     : (name > other.name);
    }
    
    bool operator==(const sound& other) const noexcept {
        return (name == other.name) && (views == other.views) 
               && (count == other.count) && (id == other.id);
    }

    private: //member variables
    long name;
    int id;
    long views;
    int count;
};

struct SoundComparator { //comparator for sorting
    bool operator()(const sound& s1, const sound& s2) const noexcept {
        return s1 < s2;
    }
};
#endif