// *****************************************************************************************
// KXC354 - Computer Graphics & Animation - 2014
// Assignment 1 & 2
// 3D Engine Code
// *****************************************************************************************
//
// Author: Tony Gray
//
// pyramid.cpp
//
// This file defines the class for pyramid objects



// -----------------------------------------------------------------------------------------
// includes
// -----------------------------------------------------------------------------------------
#include "prefix.h"
#include "pyramid.h"
#include "utility.h"



// -----------------------------------------------------------------------------------------
// globals
// -----------------------------------------------------------------------------------------
extern vector<object3d*> gShapeVector;



// -----------------------------------------------------------------------------------------
// constructor
// -----------------------------------------------------------------------------------------

pyramid::pyramid()
{
	// Initialise the object's state
	setName("pyramid");
	setColour(1.0, 0, 0, 1.0);					// default colour

	vertexCount = 5;
	faceCount = 5;
	polygonCount = 5;

	// allocate memory for the vertex and face arrays
	vertices.resize(vertexCount);
	faces.resize(faceCount);


	// Initialise the pyramid's vertices to create a pyramid centered around the origin
	vertices[0].set(0, 1, 0);				// top
	vertices[1].set(-1, -1, 1);				// front, bot, left
	vertices[2].set(1, -1, 1);				// front, bot, right
	vertices[3].set(1, -1, -1);				// back, bot, right
	vertices[4].set(-1, -1, -1);				// back,  bot, left



	// now set up the faces - note that the vertex order is always
	// specified counter-clockwise when that face is viewed front on
	faces[0].init(0, 1, 2);					// front
	faces[1].init(0, 2, 3);					// right
	faces[2].init(0, 3, 4);					// back
	faces[3].init(0, 4, 1);					// left
	faces[4].init(4, 3, 2, 1);					// top



	// calculate the face and vertex normals
	calculateNormals();


	// put the shape onto the shapeVector so it gets draw messages
	gShapeVector.push_back(this);
}



