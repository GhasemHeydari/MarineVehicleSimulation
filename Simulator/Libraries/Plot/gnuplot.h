/*
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * URL: https://github.com/martinruenz/gnuplot-cpp
 * AUTHOR: Martin Rünz, 2015
 */

#pragma once

#include <stdio.h>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <math.h>

using namespace std;

class GnuplotPipe {
private:
    vector <double> xvec, yvec;

public:
    inline GnuplotPipe(bool persist = true) {
        cout << "Opening gnuplot... ";
        pipe = popen(persist ? "gnuplot -persist" : "gnuplot", "w");
        if (!pipe)
            cout << "failed!" << endl;
        else
            cout << "succeded." << endl;
    }
    inline virtual ~GnuplotPipe(){
        if (pipe) pclose(pipe);
    }

    void sendLine(const string& text, bool useBuffer = false){
        if (!pipe) return;
        if (useBuffer)
            buffer.push_back(text + "\n");
        else
            fputs((text + "\n").c_str(), pipe);
    }

    void setTypeCSV()
    {
        sendLine("set datafile separator ','");
    }

    void grid()
    {
        sendLine("set grid");
    }

    void multiplot(bool condition){
        if (condition){
            sendLine("set multiplot");
        }else{
            sendLine("unset multiplot");
        }
    }

    void subplot(int rows, int cols, int num){
        char command[100];
        float x,y,wx,wy;
        x  = ((num-1)%cols)/float(cols);
        y  = 1-(floor((num-1)/cols)+1)/float(rows);
        wx = 1/float(cols);
        wy = 1/float(rows);
        sprintf(command,"set origin %f,%f\n",x,y);
        sendLine(command);
        sprintf(command,"set size %f,%f\n",wx,wy);
        sendLine(command);
    }

    void xylabels(char* xlabel, char* ylabel){
        char command[200];
        sprintf(command,"set xlabel '%s'",xlabel);
        sendLine(command);
        sprintf(command,"set ylabel '%s'",ylabel);
        sendLine(command);
    }

    void newplot(int num){
        char command[20];
        sprintf(command,"set term x11 %d",num);
        sendLine(command);
        subplot(1,1,1);
    }

    void xylimits(double xmin, double xmax, double ymin, double ymax){
        char command[100];
        sprintf(command,"set xrange [%lf:%lf]",xmin,xmax);
        sendLine(command);
        sprintf(command,"set yrange [%lf:%lf]",ymin,ymax);
        sendLine(command);
    }
    void xlimits(double xmin, double xmax){
        char command[100];
        sprintf(command,"set xrange [%lf:%lf]",xmin,xmax);
        sendLine(command);
    }
    void ylimits(double ymin, double ymax){
        char command[100];
        sprintf(command,"set yrange [%lf:%lf]",ymin,ymax);
        sendLine(command);
    }
    void plotPoint(double x, double y,bool newPlot,string settings)
    {
        if (newPlot)
        {
            xvec.clear();
            yvec.clear();
        }
        xvec.push_back(x);
        yvec.push_back(y);

        plotVector(xvec, yvec, settings);
    }

    void plotVector(vector <double> x, vector <double> y,string settings)
    {
        char command[64];

        string plotstr = "plot '-' " + settings;
        sendLine(plotstr);
        for (int i = 0; i<x.size(); i++)
        {
            sprintf(command, "%lf %lf",x[i],y[i]);
            sendLine(command);
        }
        sendLine("e");
    }

    void sendEndOfData(unsigned repeatBuffer = 1){
        if (!pipe) return;
        for (unsigned i = 0; i < repeatBuffer; i++) {
            for (string& line : buffer) fputs(line.c_str(), pipe);
            fputs("e\n", pipe);
        }
        fflush(pipe);
        buffer.clear();
    }
    void sendNewDataBlock(){
        sendLine("\n", !buffer.empty());
    }

//    void writeBufferToFile(const std::string& fileName){
//        std::ofstream fileOut(fileName);
//        for (string& line : buffer) fileOut << line;
//        fileOut.close();
//    }

private:
    GnuplotPipe(GnuplotPipe const&) = delete;
    void operator=(GnuplotPipe const&) = delete;

    FILE* pipe;
    vector<string> buffer;
};
