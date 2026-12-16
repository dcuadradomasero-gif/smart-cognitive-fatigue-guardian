% MATLAB visualisation used in ThingSpeak (channel 3600309)
readChannelID = 3600309;
fieldIDs = [1, 2, 3, 4, 5]; % Temp, Hum, Light, Noise, Fatigue Index

% Only the 213 samples analysed in the report (3 Dec to 16 Dec, 14:01 UTC)
[data, timeStamps] = thingSpeakRead(readChannelID, 'Fields', fieldIDs, ...
    'DateRange', [datetime(2026,12,3,0,0,0), datetime(2026,12,16,14,1,40)]);

hum = data(:,2);
light = data(:,3);
fatigue = data(:,5);
idx = 1:numel(fatigue);

figure('Position', [100, 100, 900, 500]);

subplot(2,1,1);
yyaxis left
plot(idx, light, '-o', 'LineWidth', 1.8);
ylabel('Light Sensor (ADC)');
grid on;

yyaxis right
plot(idx, hum, '--s', 'LineWidth', 1.5);
ylabel('Humidity (%)');
xline(48.5, '--k', '4 Dec', 'LabelHorizontalAlignment', 'left');
xline(187.5, '--k', '16 Dec', 'LabelHorizontalAlignment', 'left');
xlim([0 numel(idx) + 1]);
title('Wireless Environmental Telemetry vs. Edge AI Fatigue Inference');

subplot(2,1,2);
stairs(idx, fatigue, 'r-', 'LineWidth', 2.2);
xline(48.5, '--k', '4 Dec', 'LabelHorizontalAlignment', 'left');
xline(187.5, '--k', '16 Dec', 'LabelHorizontalAlignment', 'left');
xlim([0 numel(idx) + 1]);
ylim([-0.2 2.2]);
yticks([0 1 2]);
yticklabels({'0: Optimal', '1: Mild Fatigue', '2: High Fatigue'});
ylabel('AI Fatigue State');
xlabel('Sample number');
grid on;
