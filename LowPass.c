#include <stdio.h>
#include <math.h>

#define SAMPLE_RATE 44100.0
#define PI 3.14159265358979323846

typedef struct {
    double prevOutput;
    double alpha;
    double cutoff;
    double sampleRate;
} SimpleLPF;

static SimpleLPF lpf_update_alpha(SimpleLPF f) {
    double clampedCutoff = f.cutoff;
    double nyquistLimit = f.sampleRate * 0.49;

    if (clampedCutoff < 1.0) clampedCutoff = 1.0;
    if (clampedCutoff > nyquistLimit) clampedCutoff = nyquistLimit;

    f.alpha = 1.0 - exp(-2.0 * PI * clampedCutoff / f.sampleRate);
    return f;
}

SimpleLPF lpf_init(double sampleRate, double cutoff) {
    SimpleLPF f;
    f.prevOutput = 0.0;
    f.sampleRate = sampleRate;
    f.cutoff = cutoff;
    return lpf_update_alpha(f);
}

SimpleLPF lpf_set_cutoff(SimpleLPF f, double cutoff) {
    f.cutoff = cutoff;
    return lpf_update_alpha(f);
}

SimpleLPF lpf_process(SimpleLPF f, double input, double *outSample) {
    double step = f.alpha * (input - f.prevOutput);
    f.prevOutput += step;
    *outSample = f.prevOutput;
    return f;
}

int main(void) {
    double cutoffHz;
    printf("Enter cutoff frequency (Hz): ");
    if (scanf("%lf", &cutoffHz) != 1) {
        printf("Invalid input. Using 1000.0 Hz.\n");
        cutoffHz = 1000.0;
    }

    SimpleLPF filter = lpf_init(SAMPLE_RATE, cutoffHz);

    double input;
    double output = 0.0;
    printf("Enter input samples (type 'q' or press Ctrl+D to quit):\n");

    while (scanf("%lf", &input) == 1) {
        filter = lpf_process(filter, input, &output);
        printf("Output: %f | prevOutput: %f | alpha: %f\n",
               output, filter.prevOutput, filter.alpha);
    }

    return 0;
}
