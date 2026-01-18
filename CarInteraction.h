#ifndef CAR_INTERACTION_H
#define CAR_INTERACTION_H

#include "InteractionSystem.h"
#include <iostream>

class CarInteraction: public Interactable{
public:
    CarInteraction(float x,float z,std::string name)
        : Interactable(x,z,5.0f,"Inspect "+name) {
    }

    void onInteract() override {
        // „‰ÿﬁ »”Ìÿ Õ«·Ì«
        std::cout<<"Interacted with Car!"<<std::endl;

        //  »œÌ· «·—”«·…
        if(message.find("Inspect")!=std::string::npos){
            message="Leave Car View";
        } else{
            message="Inspect Car";
        }
    }
};

#endif