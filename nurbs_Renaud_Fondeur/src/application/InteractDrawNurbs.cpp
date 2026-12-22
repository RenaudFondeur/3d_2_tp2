#include "InteractDrawNurbs.h"
#include "GLTool.h"
#include "Vector2.h"
#include "Camera.h"

using namespace p3d;
using namespace std;


InteractDrawNurbs::~InteractDrawNurbs() {}

InteractDrawNurbs::InteractDrawNurbs(Nurbs *n,Camera *curve, Camera *surface,Camera *knot) {
  nurbs_=n;

  activeDraw_=D_Curve;
  drawNbPts_=100;
  draw_.resize(drawNbPts_);

  cameraCurve_=curve;
  cameraSurface_=surface;
  cameraKnot_=knot;

  updateCurve_=true;
  updateSurface_=true;

  /** RENDER **/
  for(unsigned int i=0;i<30;++i) {
    Vector3 c(double(rand())/RAND_MAX+0.5*(i%6==0 || i%6==3 || i%6==5),double(rand())/RAND_MAX+0.5*(i%6==1 || i%6==3 || i%6==4),double(rand())/RAND_MAX+0.5*(i%6==2 || i%6==4 || i%6==5));
    c.normalize();
    basisColor_.push_back(Vector4(c,1));
  }

  transformKnot_[D_U]=Matrix4::fromTranslation(-0.8,0.2,0);
  transformKnot_[D_V]=Matrix4::fromTranslation(-0.8,-0.8,0);
  transformKnot_[D_U].scale(1.5,0.7,1);
  transformKnot_[D_V].scale(1.5,0.7,1);

  activeInteract_=I_None;

  computeNurbsRequest_=false;

}


bool InteractDrawNurbs::computeSurface() {
  draw_.clear();
  if (!(nurbs_->checkNbKnot(D_U) && nurbs_->checkNbKnot(D_V))) return false;
  draw_.resize(drawNbPts_*drawNbPts_);

  /* TODO :
   * - compute each drawing point of the surface in _draw (vector of Vector3 interpreted as a grid)
   * - _nurbs->startInterval(D_U) (resp. startInterval(D_V), endInterval(D_U), endInterval(D_V)) returns the start of value u (resp. value v, end u, end v).
   * - loop on indices of _draw (size = _drawNbPts in direction U and V) and update u and v (pre compute the steps)
   *  - _nurbs->pointSurface(u,v) should give the point P(u,v)
   */
  double startU=nurbs_->startInterval(D_U);
  double endU=nurbs_->endInterval(D_U);
  double stepU=(endU-startU)/(drawNbPts_-1);
  double u=startU;

  double startV=nurbs_->startInterval(D_V);
  double endV=nurbs_->endInterval(D_V);
  double stepV=(endV-startV)/(drawNbPts_-1);
  double v=startV;


  Vector4 p;
  for(size_t i=0;i<drawNbPts_;++i) {
    u=startU;
    for(size_t j=0;j<drawNbPts_;++j) {
      draw_[i+j*drawNbPts_]=nurbs_->pointSurface(u,v);
      u+=stepU;
    }
    v+=stepV;

  }

  computeNurbsRequest_=false;

  return true;
}

bool InteractDrawNurbs::computeCurve() {
  draw_.clear();
  if (!nurbs_->checkNbKnot(D_U)) return false;
  draw_.resize(drawNbPts_);

  /* TODO :
   * - compute each drawing point of the curve in array _draw (_drawNbPts is the number of points to set; _draw is a vector of Vector3)
   * - _nurbs->startInterval(D_U) (resp. endInterval(D_U)) returns the start of value u (resp. end u).
   * - loop on indices of _draw (size = _drawNbPts) and update u
   * - _nurbs->pointCurve(u) should give the point P(u)
   */
  double start = nurbs_->startInterval(D_U);
  for (std::size_t i=0; i<drawNbPts_; i++) {
      double u = start + (nurbs_->endInterval(D_U) - start) * i / (drawNbPts_ - 1);
    draw_[i] = nurbs_->pointCurve(u);
  }

  computeNurbsRequest_=false;
  return true;
}

bool InteractDrawNurbs::computeNurbs() {
  if (activeDraw_==D_Curve) {
    return computeCurve();
  }
  else {
    return computeSurface();
  }
}




Vector3 *InteractDrawNurbs::interactPoint(size_t i) {
  return &interactPoint_[i];
}


void InteractDrawNurbs::interactUpdate(size_t i) {
  if (activeInteract_==I_Knot) {
    Vector3 unt;
    if (interactKnotSelected_>=nurbs_->nbKnot(D_U)) {
      unt=transformKnot_[D_U].inverse().transformPoint(interactPoint_[interactKnotSelected_]);
    }
    else {
      unt=transformKnot_[D_V].inverse().transformPoint(interactPoint_[interactKnotSelected_]);
    }
    double t=unt.x();
    if (t<0) t=0;
    if (t>1) t=1;
    if (interactKnotSelected_>=nurbs_->nbKnot(D_U)) {
      int k=interactKnotSelected_-nurbs_->nbKnot(D_U);
      if (k>0 && t<nurbs_->knot(D_V,k-1)) nurbs_->knot(D_V,k,nurbs_->knot(D_V,k-1));
      else if (k<nurbs_->nbKnot(D_V)-1 && t>nurbs_->knot(D_V,k+1)) nurbs_->knot(D_V,k,nurbs_->knot(D_V,k+1));
      else nurbs_->knot(D_V,k)=t;
    }
    else {
      int k=interactKnotSelected_;
      if (k>0 && t<nurbs_->knot(D_U,k-1)) nurbs_->knot(D_U,k,nurbs_->knot(D_U,k-1));
      else if (k<nurbs_->nbKnot(D_U)-1 && t>nurbs_->knot(D_U,k+1)) nurbs_->knot(D_U,k,nurbs_->knot(D_U,k+1));
      else nurbs_->knot(D_U,k)=t;
    }


  }
  else if (activeInteract_==I_Control) {
    nurbs_->control(i,Vector4(interactPoint_[i]*nurbs_->control(i).w(),nurbs_->control(i).w()));
  }

}

size_t InteractDrawNurbs::interactSize()
{
  if (activeInteract_==I_Knot) {
    return interactPoint_.size();
  }
  else if (activeInteract_==I_Control) {
    if (activeDraw_==D_Curve) {
      return nurbs_->nbControl(D_U);
    }
    else {
      return nurbs_->nbControl(D_U)*nurbs_->nbControl(D_V);
    }
  }
  else
    return 0;
}

void InteractDrawNurbs::interactInsert(size_t , const Vector3 &p) {
  interactPoint_.push_back(p);
  nurbs_->addControlU(Vector4(p,1));
  computeNurbsRequest_=true;
}


void InteractDrawNurbs::select(const Vector2 &mouse) {
  if (mouse.x()<width_/2) { // interaction on knot
    activeInteract_=I_Knot;
    cameraInteract(cameraKnot_);
    interactPoint_.clear();
    interactKnotFirstMove_=true;
    interactKnotMouseInit_=mouse.x();
    for(int i=0;i<nurbs_->nbKnot(D_U);++i) {
      interactPoint_.push_back(transformKnot_[D_U].transformPoint(Vector3(nurbs_->knot(D_U,i),0,0)));
    }
    for(int i=0;i<nurbs_->nbKnot(D_V);++i) {
      interactPoint_.push_back(transformKnot_[D_V].transformPoint(Vector3(nurbs_->knot(D_V,i),0,0)));
    }
    interactKnotSelected_=selectNearest(mouse,2);

  }
  else {
    activeInteract_=I_Control;
    interactPoint_.clear();
    for(auto &p:*nurbs_->controlv()) {
      interactPoint_.push_back(p.toPosition());
    }
    if (activeDraw_==D_Curve) {
      cameraInteract(cameraCurve_);
    }
    else {
      cameraInteract(cameraSurface_);
    }

    selectNearest(mouse,5);

  }

}

void InteractDrawNurbs::rightMove(const Vector2 &mouse) {
  if (activeInteract_==I_CurrentValue) {
    EDirection direction;
    if (mouse.y()>height_/2) direction=D_U; else direction=D_V;
    Vector3 p;
    p=cameraKnot_->windowToWorld(mouse);

    p=transformKnot_[direction].inverse().transformPoint(p);
    currentValue_[direction]=p.x();
    if (currentValue_[direction]<nurbs_->startInterval(direction)) currentValue_[direction]=nurbs_->startInterval(direction);
    else if (currentValue_[direction]>nurbs_->endInterval(direction)) currentValue_[direction]=nurbs_->endInterval(direction);
  }
}

void InteractDrawNurbs::leftMove(const Vector2 &mouse) {
  if (activeInteract_==I_Knot) {
    if (interactKnotFirstMove_) {
      if (mouse.x()==interactKnotMouseInit_) return;
      if (mouse.x()>interactKnotMouseInit_) {
        unsigned int i=interactKnotSelected_;
        while (i<interactPoint_.size()-1 && fabs(distance(interactPoint_[i+1],interactPoint_[i]))<0.0001) {
          ++i;
        }
        interactKnotSelected_=i;
        forceSelect(i);
      }
      interactKnotFirstMove_=false;
    }
    moveSelected(mouse);
    computeNurbsRequest_=true;
  }
  else {
    moveSelected(mouse);
    computeNurbsRequest_=true;
  }

}

void InteractDrawNurbs::rightClick(const Vector2 &mouse) {
  if (mouse.x()<width_/2) {
    activeInteract_=I_CurrentValue;
  }
  else {
    if (activeDraw_==D_Curve) {
      interactPoint_.clear();
      for(auto &p:*nurbs_->controlv()) {
        interactPoint_.push_back(p.toPosition());
      }
      activeInteract_=I_Control;
      if (activeDraw_==D_Curve) cameraInteract(cameraCurve_);
      else if (activeDraw_==D_Surface) cameraInteract(cameraSurface_);
      addEnd(mouse);
      computeNurbsRequest_=true;
    }
  }
}

void InteractDrawNurbs::changeValue(const Vector2 &m, double incr) {
  if (activeInteract_==I_Control) {
    int i=nearestPoint(m,5);
    if (i!=-1) {
      Vector4 *p;
      p=&((nurbs_->controlv())->at(i));
      (*p)*=incr;
      computeNurbsRequest_=true;
    }
  }

}

void InteractDrawNurbs::drawKnot() {
  p3d::apply(*cameraKnot_);
  vector<Vector3> toDraw;
  EDirection direction;

  for(int dd=0;dd<=(activeDraw_==D_Surface)?1:0;++dd) {
    direction=static_cast<EDirection>(dd); // direction is D_U or D_V
    toDraw.clear();
    for(int i=0;i<nurbs_->nbKnot(direction);++i) {
      Vector3 k=Vector3(nurbs_->knot(direction,i),0);
      toDraw.push_back(k);
    }

    glPointSize(5);

    p3d::modelviewMatrix.push();

    p3d::modelviewMatrix*=transformKnot_[direction];

    p3d::ambientColor=Vector4(1,0,0,0);

    p3d::shaderVertexAmbient();
    p3d::drawPoints(toDraw);

    if (nurbs_->inInterval(direction,currentValue_[direction])) {
      toDraw.clear();
      toDraw.push_back(Vector3(currentValue_[direction],-0.1,0));
      toDraw.push_back(Vector3(currentValue_[direction],1,0));
      p3d::ambientColor=Vector4(1,0,0,1);
      p3d::drawLineStrip(toDraw);
    }

    p3d::modelviewMatrix.pop();
  }

}


void InteractDrawNurbs::drawControl() {
  if (activeDraw_==D_Curve) {
    p3d::apply(*cameraCurve_);
    drawControlCurve();
  }
  else {
    p3d::apply(*cameraSurface_);
    drawControlSurface();
  }
}


void InteractDrawNurbs::drawControlCurve() {
  vector<Vector3> toDraw;
  for(auto &p:*nurbs_->controlv()) {
    toDraw.push_back(p.toPosition());
  }

  p3d::ambientColor=Vector4(0,0,1,0);
  p3d::shaderVertexAmbient();
  p3d::drawPoints(toDraw);
  p3d::drawLineStrip(toDraw);
}

void InteractDrawNurbs::drawControlSurface() {
  vector<Vector3> toDraw;
  for(auto &p:*nurbs_->controlv()) {
    toDraw.push_back(p.toPosition());
  }

  p3d::ambientColor=Vector4(0,0,1,0);
  p3d::shaderVertexAmbient();
  p3d::drawPoints(toDraw);
  p3d::drawGrid(toDraw,nurbs_->nbControl(D_U));
}

void InteractDrawNurbs::enableCurve() {
  drawNbPts_=100;
  nurbs_->clearControl();
  computeNurbsRequest_=true;
  activeDraw_=D_Curve;
}


void InteractDrawNurbs::enableSurface() {
  nurbs_->initControlGrid();
  drawNbPts_=50;
  computeNurbsRequest_=true;
  activeDraw_=D_Surface;
}


vector<Vector2> InteractDrawNurbs::basisRepresentation(int k,int p,const std::vector<double> &knot) {

  int nbPoint=40;
  vector<Vector2> toDraw;

  /* TODO : compute nbPoint of the representation of N(k,p) in toDraw :
   * - loop to set each point in toDraw (toDraw.push_back(Vector2(u,Nkp)),
   * - nurbs->evalNkp(k,p,u,knot) is the value of the basis function Nkp(u) for the parameter u (done in previous question)
   * - compute the representation where the basis function is non-zero (i.e. in the interval [??,??] (you have to determine the interval))
   */
  double uMin = knot[k];
  double uMax = knot[k + p + 1];
  for (int i = 0 ; i<nbPoint ; i++) {
    double u = uMin + (uMax - uMin) * i / (nbPoint - 1);
    double value = nurbs_->evalNkp(k, p, u, knot);
    toDraw.push_back(Vector2(u, value));

  }
  return toDraw;
}


void InteractDrawNurbs::drawBasis()
{
  vector<Vector2> toDraw;
  EDirection direction;

  for(int dd=0;dd<=(activeDraw_==D_Surface)?1:0;++dd) {
    direction=static_cast<EDirection>(dd); // direction is D_U or D_V
    p3d::modelviewMatrix.push();
    p3d::modelviewMatrix*=transformKnot_[direction];

    int nbBasis=nurbs_->nbKnot(direction)-nurbs_->degree(direction)-1; // number of basis curve to draw

    for(int k=0;k<nbBasis;++k) { // draw nbBasis basis functions
      toDraw.clear();
      p3d::ambientColor=basisColor_[k%30]; // color of the drawn basis curve
      p3d::shaderVertexAmbient();

      toDraw=this->basisRepresentation(k,nurbs_->degree(direction),nurbs_->knot(direction));
      // end TODO

      // draw the resulting line strip :
      p3d::drawLineStrip(toDraw);
    }
    p3d::modelviewMatrix.pop();

  }
}

void InteractDrawNurbs::drawCurve() {
  p3d::ambientColor=Vector4(1,0,0,1);
  p3d::shaderVertexAmbient();
  p3d::drawLineStrip(draw_);
}

void InteractDrawNurbs::drawSurface() {
  p3d::ambientColor=Vector4(1,0,0,1);
  p3d::shaderVertexAmbient();
  p3d::drawGrid(draw_,drawNbPts_);
}


void InteractDrawNurbs::drawNurbs() {
  if (computeNurbsRequest_) computeNurbs();
  if (activeDraw_==D_Curve) {
    p3d::apply(*cameraCurve_);
    drawCurve();
    if (nurbs_->inInterval(D_U,currentValue_[D_U])) {
      vector<Vector3> p;
      p.push_back(nurbs_->pointCurve(currentValue_[D_U]));
      p3d::drawPoints(p);
    }
  }
  else {
    p3d::apply(*cameraSurface_);
    drawSurface();
    if (nurbs_->inInterval(D_U,currentValue_[D_U]) && nurbs_->inInterval(D_V,currentValue_[D_V])) {
      vector<Vector3> p;
      p.push_back(nurbs_->pointSurface(currentValue_[D_U],currentValue_[D_V]));
      p3d::ambientColor=Vector4(0.8,0.2,0.9,1.0);
      glPointSize(10);
      p3d::shaderVertexAmbient();
      p3d::drawPoints(p);
    }
  }
}

void InteractDrawNurbs::setUniform() {
  nurbs_->knotUniform(D_U,nurbs_->nbControl(D_U)+nurbs_->degree(D_U)+1);
  nurbs_->knotUniform(D_V,nurbs_->nbControl(D_V)+nurbs_->degree(D_V)+1);
  computeNurbsRequest_=true;
}

void InteractDrawNurbs::setOpenUniform() {
  nurbs_->knotOpenUniform(D_U);
  nurbs_->knotOpenUniform(D_V);
  computeNurbsRequest_=true;
}

void InteractDrawNurbs::setBezier() {
  nurbs_->knotBezier(D_U);
  nurbs_->knotBezier(D_V);
  computeNurbsRequest_=true;
}

void InteractDrawNurbs::setCircle() {
  activeDraw_=D_Curve;
  nurbs_->setCircle();
  computeNurbsRequest_=true;
}

void InteractDrawNurbs::setRevolution() {
  if (activeDraw_==D_Curve) {
    activeDraw_=D_Surface;
    nurbs_->setRevolution(10);
    computeNurbsRequest_=true;
  }
}




