function runtime = getMeasurementSample(nObs, nBins, data, setRandomNumberGenerator)
%UNTITLED2 Summary of this function goes here
%   Detailed explanation goes here
%% inputs

if nargin > 3
    useFixedRandStream = 1;
else
    useFixedRandStream = 0;
end

%% problems
% randsample is not consistent! --> prob result is consistent, randsample changes output runtime histogram!
% solution: specify random number generator using RandStream (not feasible for codegen)

%% function
% histogram data normalized with probability: 
% edges(1) is the left edge of the first bin, and edges(end) is the right edge of the last bin.
[prob, edges] = histcounts(data, nBins, 'Normalization', 'probability');
 
% intervals between edges
intervals = 1:nBins;

if useFixedRandStream
    % set random number generator
    s = RandStream('mlfg6331_64');
    % get nObs datasamples with the probability of the distribution and fixed random number generator
    chosenInterval = randsample(s, intervals, nObs, true, prob);
else
    % get nObs datasamples with the probability of the distribution
    chosenInterval = randsample(intervals, nObs, true, prob);
end

% get lower and upper bound of chosenInterval
upperBound = edges(chosenInterval + 1);
lowerBound = edges(chosenInterval);

% select runtime within this interval (assumption: values are uniformly
% distributed within the interval!)
runtime = lowerBound + (upperBound - lowerBound) .* rand(1,1);

end

