#include <iostream>

class Camera
{
public:
    void takePhoto()
    {
        std::cout << "Taking Photo" << std::endl;
    }
};

class MusicPlayer
{
public:
    void playMusic()
    {
        std::cout << "Playing Music" << std::endl;
    }
};

class SmartPhone : public Camera, public MusicPlayer
{
public:
    void makeCall()
    {
        std::cout << "Iam Calling to another Person" << std::endl;
    }
};

int main()
{
    SmartPhone s;
    s.makeCall();
    s.playMusic();
    s.takePhoto();
    return 0;
}