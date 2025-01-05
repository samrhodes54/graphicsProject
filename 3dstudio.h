/*
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */
#pragma once

#include <iostream>
#include <fstream>
#include <memory>
#include <cmath>
#include <vector>

// Macro for index to buffer pointer conversion
#define BUFFER_OFFSET(i) (reinterpret_cast<char*>(0 + (i)))

// Vector and matrix operations
struct Vec2 {
    float values[2];
public:
    Vec2 (const float x, const float y){ this->values[0] = x; this->values[1] = y;}
};

struct Vec3 {
    float values[3];
    void changeX(float value) {
        values[0] += value;
    }
    void changeY(float value) {
        values[1] += value;
    }
    void changeZ(float value) {
        values[2] += value;
    }
public:
    Vec3 (const float x, const float y, const float z){ this->values[0] = x; this->values[1] = y; this->values[2] = z;}

    // Accessors for x, y, z
    float x() const { return values[0]; }
    float y() const { return values[1]; }
    float z() const { return values[2]; }

    // operator overloads
    Vec3 operator-(const Vec3& other) const {
        return Vec3(values[0] - other.values[0],
                    values[1] - other.values[1],
                    values[2] - other.values[2]);
    }

    Vec3& operator+=(const Vec3& other) {
        values[0] += other.values[0];
        values[1] += other.values[1];
        values[2] += other.values[2];
        return *this;
    }

    Vec3 operator+(const Vec3& other) const {
        return Vec3(values[0] + other.values[0],
                    values[1] + other.values[1],
                    values[2] + other.values[2]);
    }

    // Cross product
    Vec3 cross(const Vec3& other) const {
        return Vec3(
            values[1] * other.values[2] - values[2] * other.values[1],
            values[2] * other.values[0] - values[0] * other.values[2],
            values[0] * other.values[1] - values[1] * other.values[0]
        );
    }

    // Normalize
    Vec3 normalize() const {
        float magnitude = std::sqrt(values[0] * values[0] +
                                    values[1] * values[1] +
                                    values[2] * values[2]);
        if (magnitude == 0.0f) {
            return Vec3(0, 0, 0); // Handle zero vector case
        }
        return Vec3(values[0] / magnitude, values[1] / magnitude, values[2] / magnitude);
    }
};

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec2 texCoord;
};

// *************
// Debug macros

/*
 * Usage:
 * string s = "foo";
 * DEBUG( "Value of s is '" << s << "'");
 * -> DBG: Value of s is 'foo'
 */
#define DEBUG( msg ) \
    std::cerr << "DBG " << __FILE__ << "(" << __LINE__ << "): " << msg << std::endl

/*
 * Usage:
 * string s = "foo";
 * DEBUGVAR( s );
 * -> DBG: testfile.cpp(20) s = foo
 */
#define DEBUGVAR( var )\
    std::cerr << "DBG " << __FILE__ << "(" << __LINE__ << "): " \
    << #var << " = " << (var) << std::endl

// *************





