
# i-Pentane Property Database for OpenFOAM v7  
Thermophysical Properties and SprayFoam Simulation Case

This repository provides an implementation of **i-pentane (i-C5H12)** thermophysical properties for **OpenFOAM v7**, as well as a sample spray simulation case based on the standard `aachenBomb` tutorial.

The purpose of this repository is to demonstrate the **procedure for adding a new liquid fuel species** to OpenFOAM **without modifying the existing thermophysical estimation framework**.


---

##  OpenFOAM Version

- **OpenFOAM v7**
- Compatible with standard GCC/OpenMPI included in the v7 distribution  
- Recommended OS: **Ubuntu 20.04 LTS**
- Make sure you have sourced OpenFOAM (e.g. `source /opt/openfoam7/etc/bashrc`)

> You can check the user directory OpenFOAM uses with:
> ```bash
> echo $WM_PROJECT_USER_DIR
> ```
> Typically: $HOME/OpenFOAM/$USER-$WM_PROJECT_VERSION


---

##  Build from `$WM_PROJECT_USER_DIR` (No core changes)

The following builds both the **thermophysical model (IC5H12 library)** and a **user‑side `sprayFoam`** under your user directory.

**Clone this repository anywhere** (e.g., under your home):
```bash
git clone https://github.com/Motohiro-Oshima/of7_sprayoam_ic5h12.git
cd of7_sprayoam_ic5h12
```

## Copy the souce code ti user library
```bash
cp -r applications $WM_PROJECT_USER_DIR/
cp -r src $WM_PROJECT_USER_DIR/
```

## Build the thermophysical model (user library)
Creates a shared library in $FOAM_USER_LIBBIN (e.g., libIC5H12.so)
```bash
cd $WM_PROJECT_USER_DIR/src/thermophysicalModels/thermophysicalProperties
wmake
```

## Build the user-side sprayFoam
 Builds an application in $FOAM_USER_APPBIN (e.g., mysprayFoam)
```bash
cd "$WM_PROJECT_USER_DIR/applications/solvers/lagrangian/sprayFoam"
wmake
```

---


## Run the Sample case
```bash
cd case_file
mysprayFoam
```


## 📄 Case Overview (aachenBomb‑based)

- **Injection temperature:** 290 K  
- **Ambient temperature:** 400 K  
- **Nozzle diameter:** 150 μm 
- **Injection duration:** 1.25 ms  
- **Droplet distribution:** Rosin–Rammler  
- **Fuel model:** i‑pentane properties loaded from the user thermophysical model  

Results are intended to verify the **feasibility** and **simulation stability**.  
Quantitative agreement with experiments is **not** the purpose of this repository.

---

## Thermophysical Model Details

### Data Sources / Correlations Used

- **DIPPR 801 database**  
- **LLNL n‑heptane Detailed Mechanism**  
  - NASA polynomial form  
  - Used for missing thermodynamic parameters  
- **NSRDS (AIChE) empirical functions** for temperature‑dependent properties  
- **API‑based vapor diffusivity correlation**

⚠️ **Note:**  
Experimental vapor diffusivity data for **i‑pentane** are *not available*.  
Therefore, diffusivity is **temporarily replaced by n‑heptane values**,  
which is consistent with other OpenFOAM liquid property datasets.

---

## Included Thermophysical Properties

- Density  
- Vapor pressure  
- Heat of vaporization  
- Liquid heat capacity  
- Liquid enthalpy  
- Ideal‑gas heat capacity  
- Liquid viscosity / Vapor viscosity  
- Liquid thermal conductivity / Vapor thermal conductivity  
- Surface tension  
- Vapor diffusivity *(n‑heptane substitute)*

---

### Source Code

The full implementation can be found at:

$WM_PROJECT_USER_DIR/src/thermophysicalModels/thermophysicalProperties/liquidProperties/IC5H12/IC5H12.C

