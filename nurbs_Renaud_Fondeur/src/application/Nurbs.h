#pragma once

#include <vector>
#include "Vector4.h"
#include "Vector3.h"
#include "InteractPosition.h"

enum EDirection {D_U=0,D_V=1};

class Nurbs
{
public:
  enum EKnot {Knot_Uniform,Knot_OpenUniform,Knot_Bezier};

  virtual ~Nurbs();
  Nurbs();

  /** *********************************** **/
  /** Getters/Setters  **/


  int nbKnot(EDirection direction) {return knot_[direction].size();}
  double &knot(EDirection direction,int i) {return knot_[direction][i];}
  void knot(EDirection direction,int i,double t) {knot_[direction][i]=t;}
  const std::vector<double> &knot(EDirection direction) {return knot_[direction];}

  int nbControl(int direction) {return nbControl_[direction];}
  void degree(EDirection direction,int degree) {if (degree>=0) degree_[direction]=degree;knotRemap(direction);}
  int degree(EDirection direction) {return degree_[direction];}

  p3d::Vector4 control(int i) {return control_[i];}
  p3d::Vector4 control(int i,int j) {return control_[i+j*nbControl_[0]];}
  void control(int i,const p3d::Vector4 &p) {control_[i]=p;}
  void control(int i,int j,const p3d::Vector4 &p) {control_[i+j*nbControl_[0]]=p;}
  std::vector<p3d::Vector4> *controlv() {return &control_;}

  /// start of the interval definition
  double startInterval(EDirection direction);
  /// end of the interval definition
  double endInterval(EDirection direction);
  /// tests if u is in the interval definition
  bool inInterval(EDirection direction,double t);

  void addControlU(const p3d::Vector4 &p);

  /** *********************************** **/
  /** Knots setup **/

  bool checkNbKnot(EDirection direction);


  void knotUniform(EDirection direction,int nb=0);
  void knotOpenUniform(EDirection direction);
  void knotBezier(EDirection direction);



  void knotRemap(EDirection direction);

  /** ******************************************* **/
  /** Computations **/

  double evalNkp(int k, int p, double u, const std::vector<double> &knot);
  double evalNkp(EDirection direction, int k, int p, double u);
  p3d::Vector3 pointCurve(double u);
  p3d::Vector3 pointSurface(double u,double v);

  /** ******************************************* **/
  /** Control points manipulations **/

  void initControlGrid();
  void clearControl();
  void setCircle();
  void setRevolution(int nbV);

  /** ******************************************* **/

private:

  /** NURBS data **/
  std::vector<p3d::Vector4> control_; /// control points
  int nbControl_[2];

  std::vector<double> knot_[2];

  int degree_[2];


  // do not clone => copy constructor/operator are private
  Nurbs(const Nurbs &) {}
  Nurbs &operator=(const Nurbs &) {return *this;}
};


