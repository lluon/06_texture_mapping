#include "ofApp.h"
//#include "ofGraphicsUtil.h"
using namespace glm;

//--------------------------------------------------------------
void ofApp::setup(){
    // Setup camera (for 3D rendering)
    cam.setPosition(vec3(0., 0., 2.));
    cam.setNearClip(0.05);
    cam.setFarClip(100.);
    
    // Other setup for 3D rendering
    ofEnableDepthTest();
    ofEnableNormalizedTexCoords();
    

    if (!image.load("car_underside_ed1.png"))
    std :: cout << " Error loading image from file." << std :: endl ;
    
    image.mirror(true, false);
    
/*=======================================
  
    mesh.addVertex(vec3(1,1,0));
    mesh.addVertex(vec3(-1,1,0));
    mesh.addVertex(vec3(-1,-1,0));
    mesh.addVertex(vec3(1,-1,0));
    mesh.addTexCoord(vec2(1,1));
    mesh.addTexCoord(vec2(0,1));
    mesh.addTexCoord(vec2(0,0));
    mesh.addTexCoord(vec2(1,0));
    mesh.addTriangle(0,1,2);
    mesh.addTriangle(0,2,3);

    
    mesh = ofMesh::sphere(1.);

===================================*/
 
    //BASE MESH TRIANGLE TESSELLATION

    (OF_PRIMITIVE_TRIANGLES);
    
    int Nx = 80, Ny = Nx;
    mesh.setMode(OF_PRIMITIVE_TRIANGLES);
    for(int j=0; j < Ny; ++j){
        for(int i=0; i < Nx; ++i){
            auto uv= vec2 (i,j)/(vec2(Nx,Ny)-1.f);
            auto pos = vec3 (uv,0.);
            mesh.addVertex(pos);
            mesh.addTexCoord(uv);


            if(j<(Ny-1)&&i<(Nx-1)){
                auto k = j*Nx + i;
                mesh.addIndex(k); //left-bottom triangle
                mesh.addIndex(k+1);
                mesh.addIndex(k+Nx);
                mesh.addIndex(k+Nx);//right-top triangle
                mesh.addIndex(k+1);
                mesh.addIndex(k+Nx+1);
            }
        }
    }
    
    // PARAMETRIC TORUS FUNCTION
    
    for ( auto & p : mesh.getVertices()){
        auto t = 2. * 355./113. * p.x;
        auto l = 2. * 355./113. * (1 - p.y);
        float r= 0.2, R = 0.7;
        p = vec3 (
            (r * std::sin(l) + R) * std::cos(t),
            (r * std::sin(l) + R) * std::sin(t),
            r * std::cos(l)
        );
        p = {p.x,p.z,-p.y}; // rotate 90 around x
    }
    
    
    
    
}

//--------------------------------------------------------------
void ofApp::update(){
	//printf("frame:%u dt:%f, fps:%f (%g)\n", (unsigned)ofGetFrameNum(), ofGetLastFrameTime(), ofGetFrameRate(), ofGetTargetFrameRate());
}

//--------------------------------------------------------------
void ofApp::draw(){
	cam.begin();
	//shader.begin();
	//shader.setUniform1f("appTime", ofGetFrameNum()/ofGetTargetFrameRate());
    image.bind();
    mesh.draw();
    image.unbind();
	//shader.end();
	cam.end();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
