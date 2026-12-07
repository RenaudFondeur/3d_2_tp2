#include "GLApplication.h"
#include "GLTool.h"

#include "Vector3.h"
#include "Vector2.h"


#include <iostream>

/*!
*
* @file
*
* @brief
* @author F. Aubert
*
*/


using namespace std;
using namespace p3d;

GLApplication::~GLApplication() {
}


GLApplication::GLApplication() {

  //
  leftPanelMenu_ << "Draw NURBS (Curve)" << "Draw NURBS (Surface)" << "Uniform" << "Open Uniform" << "Bezier" << "Circle" << "Revolution";
  activeMenu_=M_Draw_Curve;


  cameraKnot_.ortho(-1,1,-1,1,-1,1);
  cameraCurve_.ortho(-2,2,-2,2,0,2);
  cameraSurface_.frustum(-frustum_,frustum_,-frustum_,frustum_,0.03,1000);
  cameraSurface_.position(0,0,10);
  cameraSurface_.lookAt(Vector3(0,0,0));

  interactDrawNurbs_=new InteractDrawNurbs(&nurbs_,&cameraCurve_,&cameraSurface_,&cameraKnot_);

  nurbs_.knotUniform(D_U,6);
  nurbs_.knotUniform(D_V,6);

  nurbs_.degree(D_U,2);
  nurbs_.degree(D_V,2);

}


/** ********************************************************************** **/
void GLApplication::initialize() {
  // appelée 1 seule fois à l'initialisation du contexte
  // => initialisations OpenGL
  glClearColor(1,1,1,1);

  glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);

  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);
  glClearDepth(1);

  p3d::initGLTool();

  // ...
}

void GLApplication::resize(int width,int height) {
  // appelée à chaque dimensionnement du widget OpenGL
  // (inclus l'ouverture de la fenêtre)
  // => réglages liés à la taille de la fenêtre
  cameraCurve_.viewport(width/2,0,width/2,height);
  cameraSurface_.viewport(width/2,0,width/2,height);
  cameraKnot_.viewport(0,0,width/2,height);
  interactDrawNurbs_->width(width);
  interactDrawNurbs_->height(height);
  // ...
}

void GLApplication::update() {
  // appelée toutes les 20ms (60Hz)
  // => mettre à jour les données de l'application
  // avant l'affichage de la prochaine image (animation)
  // ...
  Vector2 mouse(mouseX(),mouseY());

  if (mouseLeftPressed()) {
    interactDrawNurbs_->select(mouse);
  }
  if (mouseLeft()) {
    interactDrawNurbs_->leftMove(mouse);
  }
  if (mouseRightPressed()) {
    interactDrawNurbs_->rightClick(mouse);
  }
  if (mouseRight()) {
    if (interactDrawNurbs_->isModeSurface() && mouse.x()>interactDrawNurbs_->width()/2) {
      updateCameraSurface();
    }
    else {
      interactDrawNurbs_->rightMove(mouse);
    }
  }
  if (accelerateWheel()) {
    interactDrawNurbs_->changeValue(mouse,+1.1);
  }
  if (decelerateWheel()) {
    interactDrawNurbs_->changeValue(mouse,0.9);
  }




  switch (keyPressed()) {
  case Qt::Key_O:interactDrawNurbs_->degree(D_U,nurbs_.degree(D_U)-1);break;
  case Qt::Key_P:interactDrawNurbs_->degree(D_U,nurbs_.degree(D_U)+1);break;
  case Qt::Key_L:interactDrawNurbs_->degree(D_V,nurbs_.degree(D_V)-1);break;
  case Qt::Key_M:interactDrawNurbs_->degree(D_V,nurbs_.degree(D_V)+1);break;

    /*
  case Qt::Key_W:_nurbs.uniform(0);_nurbs.uniform(1);break;
  case Qt::Key_X:_nurbs.openUniform(0);_nurbs.openUniform(1);break;
  case Qt::Key_C:_nurbs.bezier(0);_nurbs.bezier(1);break;
  */
  }


}

/* ************************************************************ */

void GLApplication::updateCameraSurface() {
  if (mouseRight()) {
    Vector3 center=cameraSurface_.pointTo(Coordinate_Local,Vector3(0,0,0));
    Vector3 vertical=Vector3(0,1,0);
    cameraSurface_.translate(center,Coordinate_Local);
    cameraSurface_.rotate(-deltaMouseX()/2.0,vertical,Coordinate_Local);
    cameraSurface_.rotate(deltaMouseY()/2.0,Vector3(1,0,0),Coordinate_Local);
    cameraSurface_.translate(-center,Coordinate_Local);
  }
  if (left()) cameraSurface_.left(0.3);
  if (right()) cameraSurface_.right(0.3);
  if (forward()) cameraSurface_.forward(0.3);
  if (backward()) cameraSurface_.backward(0.3);
  if (accelerateWheel()) {
    frustum_*=1.05;
    cameraSurface_.frustum(-frustum_,frustum_,-frustum_,frustum_,0.03,1000);
  }
  if (decelerateWheel()) {
    frustum_/=1.05;
    cameraSurface_.frustum(-frustum_,frustum_,-frustum_,frustum_,0.03,1000);
  }
}


void GLApplication::draw() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


 interactDrawNurbs_->drawKnot();
 interactDrawNurbs_->drawBasis();
 interactDrawNurbs_->drawControl();
 interactDrawNurbs_->drawNurbs();

}




/** ********************************************************************** **/
/** i = button number, s = button text
 */
void GLApplication::leftPanel(size_t i,const std::string &) {
  activeMenu_=static_cast<EMenu>(i);

  switch (activeMenu_) {
  case M_Draw_Curve:interactDrawNurbs_->enableCurve();break;
  case M_Draw_Surface:interactDrawNurbs_->enableSurface();break;
  case M_Uniform:interactDrawNurbs_->setUniform();break;
  case M_OpenUniform:interactDrawNurbs_->setOpenUniform();break;
  case M_Bezier:interactDrawNurbs_->setBezier();break;
  case M_Circle:interactDrawNurbs_->setCircle();break;
  case M_Revolution:interactDrawNurbs_->setRevolution();break;
  default:break;
  }

  /*
  switch (i) {
    case 0:...;break;
    case 1:...;break;
    ...
  }
  */
}



