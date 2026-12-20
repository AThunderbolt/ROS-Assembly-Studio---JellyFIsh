#pragma once 

class MenuBar{
    public:
        bool showHierarchy = true;
        bool showProperties = true;
        bool showSettings = false;

        bool newProjectRequested = false;
        
        void Draw();
};