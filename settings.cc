class Settings
{
public:
    Settings(); // vill ta in och hantera stdinstl. för volym
    //kanske smidigare att State tar in och skickar referns? 
    void set_volume();

private:
    int volume{};
};

Settings::Settings()
    : volume{}
{};

void Settings::set_volume()
{
    return;
}

 

//g++ State.cc -lsfml-graphics -lsfml-window -lsfml-system
