// Pseudo code
// For helping code development for RE3D SAD, I show you some code sample blocks 
// such as database objects iteration, accessing properties, object selection method etc 

void objectsIteration()
{
	shapesTable = database.getShapesTable();
	shapesTableIterator = shapesTable.begin();
	while (shapesTableIterator != shapesTableIterator.end())
	{
		shapesIterator = shapesTableIterator->begin();
		ReferenceId = shapes->getReferenceId();

		if (ReferenceId != "")
		{
			segments = database->getSegmentTable();
			segment = segments->getSegment(ReferenceId);
		}

		while (shapesIterator != shapesIterator->end())
		{
			StraightCylinderShape* pShape = dynamic_cast<StraightCylinderShape*>(*shapesIterator);
			if (pShape == NULL)
				continue;
			point1 = pShape->getAxisPoint(0);	// get first point of axis
			point2 = pShape->getAxisPoint(1);	// get second point of axis
			radius = pShape->getRadius();
			length = pShape->getLength();		// get length by using axis first and second point.

			// TODO something
			shapeIterator++;
		}

		shapesTableIterator++;
	}
}

void extractSimpleLBow(StraightCylinderShape* pLeft, StraightCylinderShape* pRight, double intersectTolerance, double jointTolerance)
{
	line1 = pLeft->getAxis();
	line2 = pRight->getAxis();

	if (line1->intersectWithInfinit(line2, intersectPoint, intersectTolerance) == false)
	{
		trace("L-bow extraction command can't calculate the intersection point.");
		return;
	}

	radius1 = pLeft->getRadius();
	radius2 = pRight->getRadius();

	LBow = new LBowCylinderShape();
	LBow->setAxis(0, line1);
	LBow->setAxis(1, line2);
	LBow->setRadius(0, radius1);
	LBow->setRadius(1, radius2);

	LBow->setConnectPart(0, pLeft);
	LBow->setConnectPart(1, pRight);

	pointCenter = LBow->estimateIntersectionCenter();
	intersectRadius = LBow->estimateIntersectionRadius();

	LBow->setIntersectionCenter(pointCenter);
	LBow->setIntersectionRadius(intersectRadius);
}

double LBowCylinderShape::estimateIntersectionCenter()
{
	// For joint position decision, there are various approaches.
	// Case-1. if we have known joint position after extracting straight cylinders, we can use it.
	//
	// Case-2. but, If we have unknown joint position on each axis, we can estimate it from joint axis, radius and point cloud segment related to joint part.
	//
	// Example)
	//
	// assume that we have axis, cylinder radius related to joint inlet, intersection point between axis and referenceId or point cloud.
	// 
	// Concept diagram about joint part such as L-bow 
	//  
	//          A = joint position of axis 1 
	//     -----+-----+ I = (intersection point)
	//             .  |
	//              . |
	//            R   |
	//          *     +   B = joint position of axis 2
	//                |
	//                |
	// 
	// In this code, we assume first case (there is possibility with no curvature continuity constraint (C0 = satisfaction, C1 = no satisfaction.).
	// 
	plane = getPlane();									// by using point A, B, I, calculate and return the plane
	matrix4x4 = plane.getProjectionMatrix();			// calculate projection matrix for projecting point cloud on this plane
	axisLineA = _axisLine[0].multiply(matrix4x4);
	axisLineB = _axisLine[1].multiply(matrix4x4);

	arc = Arc::calculateTangentArc(axisLineA, axisLineB);
	projectedProjectCloud = matrix4x4.multiply(pointCloud);	// problem dimension simplify 
	radius = arc.adjustRadius(projectedCloud);				// radius value adjustment for fitting projectedPontCloud

	return radius;
}

