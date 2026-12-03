#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100.0                 
#define PI 3.14159265358979323846           

// Structure holding the filter's memory and settings
typedef struct {
    double prevOutput;                      // Remembered output from the previous sample
    double alpha;                           // Step weight (0.0 to 1.0) controlling smoothing speed
    double cutoff;                          // Cutoff frequency in Hertz (Hz)
    double sampleRate;                      // Sample rate in Hertz (Hz)
} SimpleLPF;

// Step 1: Recalculate alpha 
// (variable that controls how fast filter moves toward the new input sample on each audio tick) 
// whenever cutoff or sampleRate changes
static SimpleLPF lpf_update_alpha(SimpleLPF f) {
    double clampedCutoff = f.cutoff;        // Copy cutoff so we can safely bound it
    double nyquistLimit = f.sampleRate * 0.49; // Keep below half the sample rate to stay stable

    if (clampedCutoff < 1.0) {              // Prevent zero or negative cutoff frequencies
        clampedCutoff = 1.0;
    }
    if (clampedCutoff > nyquistLimit) {     // Prevent unstable high-frequency values near Nyquist
        clampedCutoff = nyquistLimit;
    }

    // Exponential 1-pole filter formula mapping cutoff Hz and sampleRate to alpha
    f.alpha = 1.0 - exp(-2.0 * PI * clampedCutoff / f.sampleRate);

    return f;                               // Return update
}

// Step 2: Initialise a new SimpleLPF with starting memory and cutoff frequency
SimpleLPF lpf_init(double sampleRate, double cutoff) {
    SimpleLPF f;                            // Create a local filter struct
    f.prevOutput = 0.0;                     // Start filter memory at zero (no prior sample yet)
    f.sampleRate = sampleRate;              // Store sample rate inside the struct
    f.cutoff = cutoff;                      // Store initial cutoff frequency inside the struct
    return lpf_update_alpha(f);             // Compute alpha and return the ready filter
}

// Step 3: Change the cutoff frequency later and update alpha
SimpleLPF lpf_set_cutoff(SimpleLPF f, double cutoff) {
    f.cutoff = cutoff;                      // Store the new cutoff frequency
    return lpf_update_alpha(f);             // Recalculate alpha for the new cutoff and return struct
}

// Step 4: Process one input sample and update filter state
SimpleLPF lpf_process(SimpleLPF f, double input, double *outSample) {
    double step = f.alpha * (input - f.prevOutput); // Distance toward input scaled by alpha
    f.prevOutput += step;                   // Move filter memory forward by 'step'
    *outSample = f.prevOutput;              // Write filtered sample to caller's output variable
    return f;                               // Return updated struct so prevOutput persists
}

int main(void) {
    // Step 5: Ask the user for a cutoff frequency in Hz
    double cutoffHz;
    printf("Enter cutoff frequency (Hz): ");
    if (scanf("%lf", &cutoffHz) != 1) {     // Read a double ("%lf"); fall back if invalid
        printf("Invalid input. Using 1000.0 Hz.\n");
        cutoffHz = 1000.0;
    }

    // Step 6: Create and initialise the filter with the chosen cutoff
    SimpleLPF filter = lpf_init(SAMPLE_RATE, cutoffHz);

    // Step 7: Loop over input samples and print the filtered output each step
    double input;                           // Current raw sample entered by the user
    double output = 0.0;                    // Filtered sample produced by lpf_process
    printf("Enter input samples (type 'q' or press Ctrl+D to quit):\n");

    while (scanf("%lf", &input) == 1) {     // Read one sample at a time until non-number or EOF
        filter = lpf_process(filter, input, &output); // Filter 'input' and save updated state
        printf("Output: %f | prevOutput: %f | alpha: %f\n",
               output, filter.prevOutput, filter.alpha); // Inspect values after each sample
    }

    return 0;                               // Exit cleanly
}
