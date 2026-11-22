///////////////////////////////////////////////////////////////////////////////
// Name               : InsoleAnalyze.h
// Purpose            :
// Thread Safe        : No
// Platform dependent : No
// Compiler Options   : -lm
// Author             : Tobias Schaefer
// Created            : 12.01.2025
// Copyright          : (C) 2025 Tobias Schaefer <tobiassch@users.sourceforge.net>
// Licence            : GNU General Public License version 3.0 (GPLv3)
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//
///////////////////////////////////////////////////////////////////////////////
#ifndef SRC_PROJECT_OPERATION_INSOLEANALYZE_H_
#define SRC_PROJECT_OPERATION_INSOLEANALYZE_H_

/**\class InsoleAnalyze
 * \brief Analyze the outline an determine the construction-points
 * \ingroup ObjectOperations
 * \code #include "InsoleAnalyze.h"\endcode
 *
 * Determine the construction points A-Z from a given insole.
 *
 * All operations are done on the flattened insole, but are copied to the
 * unflattened one: The construction points A-Z and the UV coordinates for the
 * outline and the insole geometry.
 *
 * The geometry of the insole is not modified to keep the insole in sync with
 * the heel geometry. The insoleFlat is centered and reoriented on J.
 */

#include "../configuration/ParameterFormula.h"
#include "../object/Insole.h"
#include "Operation.h"

#include <memory>

class InsoleAnalyze: public Operation {
public:
	InsoleAnalyze();
	virtual ~InsoleAnalyze() = default;

	virtual std::string GetName() const override;
	virtual bool CanRun() override;
	virtual bool Propagate() override;
	virtual bool HasToRun() override;
	virtual void Run() override;

private:
	/**\{
	 * \name Function for UV based operations.
	 */
	Geometry::Vertex Diff(Geometry::Vertex a, const Geometry::Vertex &b) const;
	double Dist(const Geometry::Vertex &a, const Geometry::Vertex &b) const;
	Geometry::Vertex Normal(Geometry::Vertex a) const;

	/**\brief Intersect the line loop between the points a and b.
	 *
	 * For a given edge loop the line a-b is intersected at relDistance from a
	 * to b. The intersection-points are returned in an Intersection object.
	 */
	Polygon3::Intersections Intersect(const Geometry &geo,
			const Geometry::Vertex &a, const Geometry::Vertex &b,
			double relDistance) const;

	Geometry::Vertex ClosestVertex(const Geometry::Vertex &v,
			const Geometry &dst) const;

	void MapLinear(Polygon3 &geo, const Insole::Point &p0,
			const Insole::Point &p1, double u0, double u1) const;

	void MapPointToOutline(Insole::Point &p0, Insole::Point &p1,
			Polygon3 &outline0, Polygon3 &outline1) const;

	void MapUVtoXYZ(Insole::Point &p, const Geometry &dst,
			const std::vector<Vector3> &triNormal) const;

	/**\}
	 */
public:
	std::shared_ptr<ParameterFormula> footLength;
	std::shared_ptr<ParameterFormula> ballMeasurementAngle;
	std::shared_ptr<ParameterFormula> heelDirectionAngle;
	std::shared_ptr<ParameterFormula> littleToeAngle;
	std::shared_ptr<ParameterFormula> bigToeAngle;
	std::shared_ptr<ParameterFormula> extraLength;

	std::shared_ptr<Insole> insole_in;
	std::shared_ptr<Insole> insoleFlat_in;
	std::shared_ptr<Insole> insole_out;
	std::shared_ptr<Insole> insoleFlat_out;
};

#endif /* SRC_PROJECT_OPERATION_INSOLEANALYZE_H_ */
