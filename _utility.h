#ifndef EATRIVIAL_H
#define EATRIVIAL_H

#include <Eigen/Dense>
#include <map>
#include <cmath>
#include <vector>
#include <tuple>

#include <boost/range/irange.hpp>
#include <boost/range/algorithm_ext/push_back.hpp>
#include <boost/range/combine.hpp>

#include "EaTrivial_global.h"
#include "_constants.h"
#include "geometry/eabbox.h"

// extern "C" {
//     // LAPACK header files
//     #include <lapacke.h>
// }

using namespace Eigen;
using namespace std;

typedef unsigned int color;

// 带状矩阵解析函数
// extern "C" void LAPACK_dgbsv(int* N, int* KL, int* KU, int* NRHS, double* AB, int* LDAB, int* IPIV, double* B, int* LDB, int* INFO);
extern "C" void dgbsv_(int* N, int* KL, int* KU, int* NRHS, double* AB, int* LDAB, int* IPIV, double* B, int* LDB, int* INFO);

inline std::map<int, std::map<int, int> > CHOOSE_CACHE;

int choose_using_cache(int n, int r);

int choose(int n, int r, bool use_cache);

double EATRIVIAL_EXPORT get_start_angle(const Matrix<double, 3, 2>& pts);

double EATRIVIAL_EXPORT get_span_angle(const Matrix3d& pts, double startAngle);

Matrix3d EATRIVIAL_EXPORT rotation_about_z(double angle);

Matrix3d EATRIVIAL_EXPORT z_to_vector(const Vector3d& vector);

Matrix3d EATRIVIAL_EXPORT rotation_matrix(double angle, const Vector3d& axis);

void EATRIVIAL_EXPORT _shift(MatrixXd& pts, const Vector3d& v3d);

std::tuple<int, double> EATRIVIAL_EXPORT _integer_interpolate(int start, int end, double alpha);

float EATRIVIAL_EXPORT _interpolate(float start, float end, float alpha);

double EATRIVIAL_EXPORT _interpolated(double start, double end, double alpha);

color EATRIVIAL_EXPORT _interpolate(color start, color end, float alpha);

void EATRIVIAL_EXPORT _interpolateargb(color start, color end, double alpha, uint8_t& r, uint8_t& g, uint8_t&b, uint8_t& a);

Vector3d EATRIVIAL_EXPORT _interpolate_v3d(Vector3d start, Vector3d end, double alpha);

MatrixXd EATRIVIAL_EXPORT _interpolate(
        MatrixXd start,
        MatrixXd end,
        double alpha);

Matrix<double, 4, 1, Eigen::DontAlign> EATRIVIAL_EXPORT _interpolateclr(
        Matrix<double, 4, 1, Eigen::DontAlign> start,
        Matrix<double, 4, 1, Eigen::DontAlign> end,
        double alpha);

template<typename T,
         typename TIter = decltype(std::begin(std::declval<T>()))>
constexpr auto EATRIVIAL_EXPORT _enumerate(T && iterable)
{
    struct iterator
    {
        size_t i;
        TIter iter;
        bool operator != (const iterator & other) const { return iter != other.iter; }
        void operator ++() { ++i, ++iter;}
        auto operator *() const { return std::tie(i, *iter); }
    };

    struct iterable_wrapper
    {
        T iterable;
        auto begin() { return iterator{0, std::begin(iterable)}; }
        auto end() { return iterator{ 0, std::end(iterable)}; }
    };

    return iterable_wrapper{ std::forward<T>(iterable)};
}

template <typename T>
inline std::vector<T> EATRIVIAL_EXPORT _arange(T start, T stop, T step = 1) {
    std::vector<T> values;
    for (T value = start; value < stop; value += step)
        values.push_back(value);
    return values;
}

std::vector<double> EATRIVIAL_EXPORT _linspace(double start, double end, int num);

int solve_banded(int n, int l, int u,
                        double* ab,
                        double* b);

tuple<MatrixXd, MatrixXd> EATRIVIAL_EXPORT get_smooth_handle_points(const MatrixXd& points);

std::vector<Matrix<double, 3, 4> > EATRIVIAL_EXPORT gen_cubic_bezier_tuples_from_points(MatrixXd pnts);

VectorXd EATRIVIAL_EXPORT bezier1(MatrixXd points, double t);

bool EATRIVIAL_EXPORT consider_points_equals_2d(Vector3d p0, Vector3d p1);

bool EATRIVIAL_EXPORT areAlmostEqual(double a, double b, double epsilon = 1e-5);

std::vector<MatrixXd> EATRIVIAL_EXPORT _gen_subpaths_from_points(MatrixXd& points);

MatrixXd EATRIVIAL_EXPORT partial_bezier_points(MatrixXd points, double a, double b);

double EATRIVIAL_EXPORT getAngle(Vector3d p, Vector3d p0);
double EATRIVIAL_EXPORT getArcAngle(Vector3d p, Vector3d p0);

double EATRIVIAL_EXPORT getAngle2d(Vector2d p, Vector2d p0);

Vector3d EATRIVIAL_EXPORT getPerpendicularFoot(Vector3d p, Vector3d a, Vector3d b);

Vector3d EATRIVIAL_EXPORT rotate_vector(Vector3d vector, double angle, Vector3d axis);

std::vector<Vector3d> EATRIVIAL_EXPORT compass_directions(int n, Vector3d start_vect);

Vector3d EATRIVIAL_EXPORT _point_from_proportion(const MatrixXd& path, double alpha);

// Utility function to get the dimension with the largest absolute value
int EATRIVIAL_EXPORT get_largest_dimension(const Eigen::Vector3d& vect);
double EATRIVIAL_EXPORT binary_search(const std::function<double(double)>& function,
                                      double target,
                                      double lower_bound,
                                      double upper_bound,
                                      double tolerance = 1e-4);

//===================================================================================
// Utility to format a double to a string with 4 decimal places
std::string EATRIVIAL_EXPORT formatDouble(double value, int decimalplaces = 4);

std::string EATRIVIAL_EXPORT colorToHex(color clr);

unsigned int EATRIVIAL_EXPORT hexToColor(const char* hex);

bool EATRIVIAL_EXPORT isColorCloseToWhite(uint32_t color, uint32_t threshold);

class EATRIVIAL_EXPORT EaTrivial
{
public:
    EaTrivial();
};

#endif // EATRIVIAL_H
