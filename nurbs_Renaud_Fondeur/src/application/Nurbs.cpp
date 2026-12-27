#include "Nurbs.h"
#include <cmath>
#include <iostream>

#include "Vector3.h"
#include "Matrix4.h"

using namespace std;
using namespace p3d;

Nurbs::~Nurbs() {
}

Nurbs::Nurbs() {
  control_.clear();
  nbControl_[D_U]=0;
  nbControl_[D_V]=0;
  knot_[D_U].clear();
  knot_[D_V].clear();
  degree_[D_U]=0;
  degree_[D_V]=0;

}

double Nurbs::startInterval(EDirection direction) {
  return knot_[direction][degree_[direction]];
}

double Nurbs::endInterval(EDirection direction) {
  return knot_[direction][nbControl_[direction]]-0.00001;
}


bool Nurbs::inInterval(EDirection direction, double u) {
  return (u>=startInterval(direction) && u<=endInterval(direction));
}


void Nurbs::knotUniform(EDirection direction,int nb) {
  knot_[direction].resize(nb);
    for (int i = 0; i < nb; i++) {
      double res = static_cast<double> (i) / (nb - 1);
      knot_[direction][i] = res;
    }
}


/** Eval the basis function Nkp(t) for the knot vector knot **/
double Nurbs::evalNkp(int k,int p,double u,const std::vector<double> &knot) {
  if (p == 0) {
        if (knot[k] <= u && u < knot[k+1]) {
      return 1.0;
    }
    return 0.0;
  }

  double left = 0.0;
  double right = 0.0;

  double denom1 = knot[k + p] - knot[k];
  if (denom1 != 0.0) {
    left = (u - knot[k]) / denom1 * evalNkp(k, p - 1, u, knot);
  }

  double denom2 = knot[k + p + 1] - knot[k + 1];
  if (denom2 != 0.0) {
      right = (knot[p + k + 1] - u) / denom2 * evalNkp(k + 1, p - 1, u, knot);
  }

  return left + right;
}


double Nurbs::evalNkp(EDirection direction,int k,int p,double t) {
  return evalNkp(k,p,t,knot_[direction]);
}


void Nurbs::clearControl() {
  nbControl_[D_U]=0;
  nbControl_[D_V]=0;
  control_.clear();
}

void Nurbs::initControlGrid() {
  nbControl_[D_U]=5;
  nbControl_[D_V]=4;
  control_.clear();
  double u=-1;
  double v=-1;
  double stepU=2.0/(nbControl_[D_U]-1);
  double stepV=2.0/(nbControl_[D_V]-1);
  for(int i=0;i<nbControl_[D_V];++i) {
    u=-1;
    for(int j=0;j<nbControl_[D_U];++j) {
      control_.push_back(Vector4(u,v,double(rand())/RAND_MAX-0.5,1));
      u+=stepU;
    }
    v+=stepV;
  }
  knotRemap(D_U);
  knotRemap(D_V);
}


void Nurbs::addControlU(const Vector4 &p) {
  control_.push_back(p);
  nbControl_[D_U]++;
  knotRemap(D_U);
}


Vector3 Nurbs::pointCurve(double u) {
  Vector4 result(0,0,0,0);
/* TODO :
 * - compute P(t) in result. Use the direction D_U only (curve)
 * - control(i) : control points
 * - nbControl(D_U) : number of control points
 * - evalNkp(k,p,u,_knot[D_U]) to eval basis function
 */
  for (int k=0; k<nbControl(D_U); k++) {
    result += evalNkp(k, degree(D_U), u, knot_[D_U]) * control(k);
  }


  return Vector3(result.x(),result.y(),result.z());
}


Vector3 Nurbs::pointSurface(double u,double v) {
  Vector4 result(0,0,0,0);
  /* TODO :
   * - compute P(u,v) in result.
   * - control(i,j) : control points (i= indice in direction D_U, j=indice in direction D_V)
   * - nbControl(D_U), nbControl(D_V) to know the number of control points in each direction.
   * - degree(D_U), degree(D_V) to get the degree in each direction.
   * - evalNkp(k,p,t,_knot[<D_U or D_V>]) to eval basis function in each direction
   */

  return result.toPosition(); // divide by w
}



void Nurbs::knotRemap(EDirection direction) {
  while (!checkNbKnot(direction)) {
    int nb=nbKnot(direction);
    knot_[direction].push_back(knot_[direction][nbKnot(direction)-1]);
    for(unsigned int i=nb-1;i>0;--i) {
      knot_[direction][i]=knot_[direction][i+1]-(knot_[direction][i]-knot_[direction][i-1])*(nb-1)/nb;
    }
  }
}


bool Nurbs::checkNbKnot(EDirection direction) {
  return (nbKnot(direction)>=nbControl(direction)+degree(direction)+1);
}


void Nurbs::knotOpenUniform(EDirection direction) {
  knot_[direction].resize(nbControl(direction)+degree(direction)+1);

  int size = nbControl(direction)+degree(direction)+1;
  for (int i = 0; i<degree(direction) + 1; i++) {
    knot_[direction][i] = 0.0;
    knot_[direction][size - 1 - i] = 1.0;
  }
  int ninteriorPoint = nbControl(direction) - degree(direction) - 1;
  for (int i=0; i<ninteriorPoint; i++){
    knot_[direction][degree(direction) + 1 + i] = static_cast<double>(i + 1) / (ninteriorPoint + 1);
  }

}


void Nurbs::knotBezier(EDirection direction) {
  int p = nbControl(direction) - 1;
  degree_[direction] = p;


  int size = nbControl(direction) + p + 1;

  knot_[direction].resize(size);

  for (int i = 0; i <= p; ++i) {
    knot_[direction][i] = 0.0;
    knot_[direction][size - 1 - i] = 1.0;
    }
}


void Nurbs::setCircle() {
  /* Have to set : _control, _degree[D_U], _knot[D_U], _nbControl[D_U]
   *
   */
  control_.clear();

}


void Nurbs::setRevolution(int nbV) {
  if (nbV<2) return;
  nbControl_[D_V]=nbV;
  degree_[D_V]=degree_[D_U];
  control_.resize(nbControl_[D_U]*nbControl_[D_V]);
  knotRemap(D_V);
  knotOpenUniform(D_V);

  double stepTheta=360.0/(nbV-1);
  double theta=stepTheta;
  Matrix4 rotate;
  for(int slice=nbControl(D_U);slice<nbControl(D_U)*nbControl(D_V);slice+=nbControl(D_U)) {
    rotate=Matrix4::fromAngleAxis(theta,0,1,0);
    for(int istack=0;istack<nbControl(D_U);++istack) {
      control_[slice+istack]=rotate*control_[istack];
    }
    theta+=stepTheta;
  }
}



