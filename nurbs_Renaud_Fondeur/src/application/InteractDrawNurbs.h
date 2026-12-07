#pragma once

#include "InteractPosition.h"
#include "Nurbs.h"
#include "Matrix4.h"

class InteractDrawNurbs : public p3d::InteractPosition
{
  enum EDraw {D_Curve,D_Surface};
  enum EInteract {I_Knot,I_Control,I_CurrentValue,I_None};

public:
  virtual ~InteractDrawNurbs();
  InteractDrawNurbs(Nurbs *n, p3d::Camera *curve, p3d::Camera *surface, p3d::Camera *knot);


  /** ***************************************** **/
  /** INTERACTION **/
  p3d::Vector3 *interactPoint(size_t i) override;
  void interactUpdate(size_t i) override;
  size_t interactSize() override;
  void interactInsert(size_t, const p3d::Vector3 &p) override;
  //double *interactValue(unsigned int i);


  void select(const p3d::Vector2 &mouse);
  void leftMove(const p3d::Vector2 &mouse);
  void rightClick(const p3d::Vector2 &mouse);
  void rightMove(const p3d::Vector2 &mouse);
  void changeValue(const p3d::Vector2 &m, double incr);


  void width(int width) {width_=width;}
  void height(int height) {height_=height;}
  int width() {return width_;}
  int height() {return height_;}

  void degree(EDirection direction,int d) {nurbs_->degree(direction,d);computeNurbsRequest_=true;}

  void enableCurve();
  void enableSurface();

  void setUniform();
  void setOpenUniform();
  void setBezier();

  /** ******************************************* **/
  /** DRAWING **/
  void drawKnot();
  void drawControlCurve();
  void drawControlSurface();
  void drawBasis();
  void drawCurve();
  void drawSurface();
  void drawNurbs();

  bool computeCurve();
  bool computeSurface();
  bool computeNurbs();


  /** ******************************************* **/
  /// switches to surface mode (all data are defined with 2 directions U and V)
  void modeSurface() {activeDraw_=D_Surface;}
  /// switches to curve mode (all data are defined in only 1 direction; direction V should be ignored).
  void modeCurve() {activeDraw_=D_Curve;}

  /// checks if mode is curve
  bool isModeCurve() {return activeDraw_==D_Curve;}
  /// checks if mode is surface
  bool isModeSurface() {return activeDraw_==D_Surface;}



  void drawControl();
  void setCircle();
  void setRevolution();
  std::vector<p3d::Vector2> basisRepresentation(int k, int p, const std::vector<double> &knot);
private:
  Nurbs *nurbs_;


  EDraw activeDraw_; /// = D_Curve or D_Surface (for D_Curve, all data for direction V are ignored).
  EInteract activeInteract_;

  std::vector<p3d::Vector3>  interactPoint_;
  bool interactKnotFirstMove_;
  int interactKnotMouseInit_;
  int interactKnotSelected_;


  bool updateCurve_,updateSurface_; /// to avoid computation when drawing

  std::vector<p3d::Vector4> basisColor_; // color for basis functions

  size_t drawNbPts_; // number of points of the drawn nurbs in each direction U and V
  std::vector<p3d::Vector3> draw_; // points of the NURBS to draw

  p3d::Camera *cameraCurve_,*cameraSurface_,*cameraKnot_;
  p3d::Matrix4 transformKnot_[2];

  int width_,height_;
  bool computeNurbsRequest_;

  double currentValue_[2];

};


