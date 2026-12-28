#pragma once
#include "../Network/Matrix.hpp"

#include <cmath>
class Terrain{
    private:
        float worldHeight;
        float worldWidth;

        float spacing;

        
        Matrix<float> gridPoints;
        RandomGen gen;

    public:
        Terrain(float worldH,float worldW,float spac):worldHeight(worldH),worldWidth(worldW),spacing(spac),gridPoints(std::ceil(worldHeight/spacing) + 1,std::ceil(worldWidth/spacing)+1){
            gridPoints.randomize(gen,0,1);
        }

        float getHeight(float x,float y) const{
            float xd = x/spacing;

            int column = std::floor(xd);
            float tx = xd - column;
            float yd = y/spacing;
            int row = std::floor(yd);
            float ty = yd-row;

            float tLeft = gridPoints(row,column);
            float tRight = gridPoints(row,column+1);


            float bLeft = gridPoints(row+1,column);
            float bRight = gridPoints(row+1,column+1);


            return lerp(lerp(tLeft,tRight,tx),lerp(bLeft,bRight,tx),ty);

        }

        float lerp(float a , float b, float t) const{
            return a + t*(b-a);
        }

        bool isLand(float x,float y) const{

            if(x < 0 || y < 0 || x >=worldWidth || y >= worldHeight) return false;
            return getHeight(x,y)>0.5;
        }
};