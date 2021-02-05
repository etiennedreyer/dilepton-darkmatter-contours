#!/bin/bash
#SBATCH --account=ctb-stelzer
#SBATCH --time=2:00:00   # time (DD-HH:MM)
#SBATCH --mem=4G         # memory (per node)
#SBATCH --job-name=MadDM
#SBATCH --array=0-30

export VAR=$SLURM_ARRAY_TASK_ID

module load python/2.7
module load scipy-stack
source /home/edreyer/ENV_python27/bin/activate

cd /project/6001319/edreyer/MG5_aMC_v2_9_0/
pwd
mkdir /scratch/edreyer/MG_output/relic_couplingmass_A2_${VAR}
cp -r /project/6001319/edreyer/MG5_aMC_v2_9_0/models/DMsimp_s_spin1 /scratch/edreyer/MG_output/relic_couplingmass_A2_${VAR}/DMsimp_s_spin1_${VAR}

python bin/maddm.py scripts/run_couplingmass_A2_${VAR}.dat
