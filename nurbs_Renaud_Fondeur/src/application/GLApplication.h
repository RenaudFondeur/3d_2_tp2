#pragma once

#include "GLWidget.h"

#include "Camera.h"
#include "Vector2.h"

#include "Nurbs.h"
#include "InteractDrawNurbs.h"

#include <string>

/*!
*
* @file
*
* @brief
* @author F. Aubert
*
*/


class GLApplication : public GLWidget {
  Q_OBJECT
public:
  enum EMenu {M_Draw_Curve, M_Draw_Surface,M_Uniform,M_OpenUniform,M_Bezier,M_Circle,M_Revolution};
  EMenu activeMenu_;

  GLApplication();
  ~GLApplication() override;


  /** ***** **/
  /** GLApplication must implement these methods : */
  void initialize() override;
  void update() override;
  void draw() override;
  void resize(int width,int height) override;

  QSize sizeHint() const override {return QSize(512,512);}
  /** ***** **/

  void leftPanel(size_t i, const std::string &) override;

  /** ***** **/

  void updateCameraSurface();


private:
  p3d::Camera cameraCurve_,cameraSurface_,cameraKnot_;
  double frustum_=0.01;


  Nurbs nurbs_;
  InteractDrawNurbs *interactDrawNurbs_;

};


