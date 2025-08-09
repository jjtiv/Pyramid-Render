#include <iostream>
#include <fstream>
#include <strstream>
#include <math.h>
#include <cmath>
#include <C:\Toolbox\Eigen3\Eigen\Dense>


using namespace std;

struct Point{
    float x;
    float y;
    float z;
};

struct Triangle{
    array<Point, 3> points;
    Eigen::Vector3f color = {0,0,0};
    float tval = 0;
};

void calcRay(){
    
}

float hitCheck(Triangle curr, Eigen::Vector3f eye, Eigen::Vector3f D){
    Eigen::Matrix3f A;
    Eigen::Vector3f x;
    Eigen::Vector3f b = {eye[0] - curr.points[0].x, eye[1] - curr.points[0].y, eye[2] - curr.points[0].z};
    // b.normalize();
    A << (curr.points[1].x - curr.points[0].x), (curr.points[2].x - curr.points[0].x), (-1 * D[0]),
        (curr.points[1].y - curr.points[0].y), (curr.points[2].y - curr.points[0].y), (-1 * D[1]),
        (curr.points[1].z - curr.points[0].z), (curr.points[2].z - curr.points[0].z), (-1 * D[2]);

    x = A.inverse() * b;
    float alpha = x[0];
    float beta = x[1];
    float t = x[2];
    if(alpha < 0 || beta < 0 || t < 0 || (alpha + beta) > 1){
        return 0;
    }

    return t;
}

int main(){
    ifstream file("../tetra-3.nff");
    if(!file.is_open()){
        cout << "Unable to open file." << endl;
        return 1;
    }

    int *pixels = nullptr;

    //float bcolor[3] = {0,0,0};
    Eigen::Vector3f bcolor(0,0,0);

    //float from[3];
    Eigen::Vector3f from;
    //float at[3];
    Eigen::Vector3f at;
    //float up[3];
    Eigen::Vector3f up;
    float angle;
    float hither;
    //int resolution[2];
    Eigen::Vector2d resolution;
    int HEIGHT;
    int WIDTH;


    //Eigen::Vector8f fill;
    float fill[8];
    
    vector<Triangle> vertices;

    string line;
    while (getline(file, line)){
        char cmd;
        stringstream ss(line);
        ss >> cmd;
        switch(cmd){
            case 'b':
                ss >> bcolor[0] >> bcolor[1] >> bcolor[2];
                break;
            
            case 'v':
                for(int i = 0; i < 6; i++){
                    getline(file, line);
                    stringstream ss(line);
                    string subcmd;
                    ss >> subcmd;
                    if(subcmd == "from"){
                        ss >> from[0] >> from[1] >> from[2];
                    }else if(subcmd == "at"){
                        ss >> at[0] >> at[1] >> at[2];
                    }else if(subcmd == "up"){
                        ss >> up[0] >> up[1] >> up[2];
                    }else if(subcmd == "angle"){
                        ss >> angle;
                    }else if(subcmd == "hither"){
                        ss >> hither;
                    }else if(subcmd == "resolution"){
                        ss >> resolution[0] >> resolution[1];
                        WIDTH = resolution[0];
                        HEIGHT = resolution[1];
                        if (pixels) {
                            delete[] pixels;
                        }
                        pixels = new int[WIDTH * HEIGHT * 3];
                        
                    }
                }
                cmd = 0;
                cout << "Camera loaded." << endl;
                break;

            case 'f':
                ss >> fill[0] >> fill[1] >> fill[2] >> fill[3] >> fill[4] >> fill[5] >> fill[6] >> fill[7];
                break;

            case 'p':{
                cout << "Processing polygon." << endl;
                int vert = 0;
                ss >> vert;
                Triangle curr;
                Point temp;
                for(int i = 0; i < vert; i++){
                    file >> temp.x >> temp.y >> temp.z;
                    curr.points[i] = temp;                    
                }
                curr.color[0] = fill[0];
                curr.color[1] = fill[1];
                curr.color[2] = fill[2];
                vertices.push_back(curr);

                cmd = 0;
                break;
            }
            case 's':
                break;

            default:
                break;
        }
    }
    file.close();


    cout << "Printing polygons:" << endl;
    for (const auto& v : vertices) {
        cout << "(" << v.points[0].x << ", " << v.points[0].y << ", " << v.points[0].z << ")\n";
        cout << "(" << v.points[1].x << ", " << v.points[1].y << ", " << v.points[1].z << ")\n";
        cout << "(" << v.points[2].x << ", " << v.points[2].y << ", " << v.points[2].z << ")\n";
        cout << endl;
    }


    Eigen::Vector3f eye(from[0], from[1], from[2]);
    Eigen::Vector3f W = (from - at).normalized();
    Eigen::Vector3f U = up.cross(W).normalized();
    Eigen::Vector3f V = W.cross(U).normalized();

    //d = 1
    float radian = angle * M_PI / 180.0;
    float h = (2 * tan(radian / 2)) / WIDTH;
    float w = -1;
    float u;
    float v;
    
    Eigen::Vector3f wpoint;
    Eigen::Vector3f ray;
    Eigen::Vector3f D;
    


    for(int i = 0; i < WIDTH; i++){
        for(int j = 0; j < HEIGHT; j++){
            vector<Triangle> hitTrack;
            u = -1 * tan(radian / 2) + (h / 2) + (i*h);
            v = tan(radian / 2) * (HEIGHT / WIDTH) - (h/2) - (j*h);

            wpoint = U*u + V*v + W*w + eye;
            D = (wpoint - eye).normalized();

            bool flag = false;
            for (auto& curr : vertices) {
                float tempT = hitCheck(curr, eye, D);
                if(tempT){
                    flag = true;
                    curr.tval = tempT;
                    hitTrack.push_back(curr);
                }
            }
            if(flag == true){
                Triangle close = hitTrack.at(0);
                for(const auto& hitcount : hitTrack){
                    if(close.tval < hitcount.tval){
                        close = hitcount;
                    }
                }

                pixels[(j * WIDTH + i) * 3] = close.color[0] * 255;
                pixels[(j * WIDTH + i) * 3 + 1] = close.color[1] * 255;
                pixels[(j * WIDTH + i) * 3 + 2] = close.color[2] * 255;
                cout << "red pixel" << endl;
            }else{
                pixels[(j * WIDTH + i) * 3] = bcolor[0] * 255;
                pixels[(j * WIDTH + i) * 3 + 1] = bcolor[1] * 255;
                pixels[(j * WIDTH + i) * 3 + 2] = bcolor[2] * 255;
                cout << "blue pixel" << endl;
            }
            hitTrack.clear();
        }
    }


    ofstream outfile("../render.ppm");
    if(outfile.is_open()){
        outfile << "P3" << '\n' << WIDTH << ' ' << HEIGHT << '\n' << 255 << '\n';
        for (int i = 0; i < (WIDTH * HEIGHT * 3); i += 3) {
           // cout << pixels[i] << " " << pixels[i + 1] << " " << pixels[i + 2] << "\n";
            outfile << pixels[i] << " " << pixels[i + 1] << " " << pixels[i + 2] << "\n";
        }

        

    }
    outfile.close();




    if(pixels){
        delete[] pixels;
        pixels = nullptr;
    }
    
    cout << "done" << endl;


    return 0;
}