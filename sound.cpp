#include "sound.h"

sound::sound(long name, int count, long views, int id){ //constructor
    this->name = name;
    this->count = count;
    this->views = views;
    this->id = id;
}
//member functions
long sound::getName() const{
    return name;
}
long sound::getViews() const{
    return views;
}
int sound::getCount() const{
    return count;
}
int sound::getID() const{
    return id;
}