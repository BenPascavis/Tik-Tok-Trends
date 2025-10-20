#include "hashtag.h"

hashtag::hashtag(std::string text, int count, long views){ //constructor
    this->text = text;
    this->count = count;
    this->views = views;
}
//member functions
std::string hashtag::getText() const{
    return text;
}
int hashtag::getCount() const{
    return count;
}
long hashtag::getViews() const{
    return views;
}