#pragma once

#include <iostream>
#include <cstdio>
#include <string>
#include <glm/glm.hpp>

using namespace glm;
class debug {

	public:
		static void test()
		{
			std::cout << "hello from dbug" << std::endl;
		}

		static std::string vec3_to_string( vec3 v )
		{
			return std::to_string( v.x ) + ' ' + std::to_string( v.y ) + ' ' + std::to_string( v.z );
		}

		static void print_vec3( vec3 v )
		{
			printf( "x: %f\ty: %f\tz: %f\n", v.x, v.y, v.z );
		}

		static void print_ivec3( ivec3& v )
		{
			printf( "x: %i\ty: %i\tz: %i\n", v.x, v.y, v.z );
		}

		static void print_vec2( vec2& v )
		{
			printf( "x: %f\ty: %f\n", v.x, v.y );
		}
};
