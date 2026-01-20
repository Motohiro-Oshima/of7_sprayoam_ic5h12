/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2018 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

\*---------------------------------------------------------------------------*/

#include "IC5H12.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
    defineTypeNameAndDebug(IC5H12, 0);
    addToRunTimeSelectionTable(liquidProperties, IC5H12,);
    addToRunTimeSelectionTable(liquidProperties, IC5H12, dictionary);
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::IC5H12::IC5H12()
:
//https://webbook.nist.gov/cgi/cbook.cgi?ID=C78784&Mask=4#ref-1
    liquidProperties

    (
        72.150,
        460.43,
        3.3812e+6,
        0.306,
        0.270,
        113.25,
        1.1569e-4,
        300.99,
        4.3363e-31,
        0.2275,
        1.3857e+4
    ),

/*
    (
        72.150, //Molecular weight---
        460.43, //Critical Temp.---
        3.3812e+6,  //Critical Press. [Pa]---
        0.306, //Critical Vol. [m3/kmol]---
        0.270, //Critical compressibility factor---
        113.25, //Triple Point Temp.---
        1.1569e-4, //Triple Point Pressure---
        300.99, //Normal Boiling Point---
        4.3363e-31, //Dipole Moment---
        0.2275, //Pitzer's accentric factor
        1.3857e+4 //Solubility parameter [(J/m3)0.5]---
    ),
*/
    rho_(66.37038, 0.27815, 460.4, 0.28667),
    pv_(71.308, -4976, -7.7169, 8.7271e-06, 2.0),
    hl_(460.43, 5.2253e+5, 3.9520e-1, 0.0, 0.0, 0.0),
    Cp_
    (
        1501.065,
        2.02359624,
        -0.00404719,
        2.0929e-5,
        0.0,
        0.0
    ),
    h_
    (
        -3124090,
        1818.086819,
        1.522861242,
        -0.00034906,
        4.07806e-8,
        -1.89708e-12
    ),
    Cpg_(9.9182e+2, 5.4387e+3, 6.3720e+2, 1.0017),
    B_
    (
        2.3937e-3,
       -2.6016,
       -231850.0,
        3.9169e+16,
        3.3126e+16
    ),
    mu_(-12.596, 889.11, 0.20469, 0.0, 0.0),
    mug_(2.4344e-08, 0.97376, -91.597, 18720.0),
    kappa_(0.21246, -0.00033581, 0.0, 0.0, 0.0, 0.0),
    kappag_(0.0008968, 0.7742, 456.0, 230640.0),
    sigma_(460.43, 0.050926, 1.2078, 0.0, 0.0, 0.0),
    D_(147.18, 20.1, 72.150, 28) // note: Same as nHeptane
{}


Foam::IC5H12::IC5H12
(
    const liquidProperties& l,
    const NSRDSfunc5& density,
    const NSRDSfunc1& vapourPressure,
    const NSRDSfunc6& heatOfVapourisation,
    const NSRDSfunc0& heatCapacity,
    const NSRDSfunc0& enthalpy,
    const NSRDSfunc3& idealGasHeatCapacity,
    const NSRDSfunc4& secondVirialCoeff,
    const NSRDSfunc1& dynamicViscosity,
    const NSRDSfunc2& vapourDynamicViscosity,
    const NSRDSfunc0& thermalConductivity,
    const NSRDSfunc2& vapourThermalConductivity,
    const NSRDSfunc6& surfaceTension,
    const APIdiffCoefFunc& vapourDiffussivity
)
:
    liquidProperties(l),
    rho_(density),
    pv_(vapourPressure),
    hl_(heatOfVapourisation),
    Cp_(heatCapacity),
    h_(enthalpy),
    Cpg_(idealGasHeatCapacity),
    B_(secondVirialCoeff),
    mu_(dynamicViscosity),
    mug_(vapourDynamicViscosity),
    kappa_(thermalConductivity),
    kappag_(vapourThermalConductivity),
    sigma_(surfaceTension),
    D_(vapourDiffussivity)
{}


Foam::IC5H12::IC5H12(const dictionary& dict)
:
    IC5H12()
{
    readIfPresent(*this, dict);
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void Foam::IC5H12::writeData(Ostream& os) const
{
    liquidProperties::writeData(*this, os);
}


// * * * * * * * * * * * * * * * Ostream Operator  * * * * * * * * * * * * * //

Foam::Ostream& Foam::operator<<(Ostream& os, const IC5H12& l)
{
    l.writeData(os);
    return os;
}


// ************************************************************************* //
