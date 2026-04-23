t_max = 5*60;


% ECG:
t = (0.16:0.5:t_max)';
rest = 72;
mag = 45;
t_peak = 105;
t_width = 30;
noise = 5;
k = exp(-(-3:0.08:3).^2); k = k ./sum(k);

ECG = [ t rest+mag*conv(t<t_peak+t_width & t>t_peak-t_width, k, 'same')+noise*randn(size(t)) ];


% ACC:
t = (0:0.1:t_max)';
rest = [ 0 0 9.8 ];
mag = 15;
t_peak = 75;
t_width = 20;
noise = 2;
f=0.3;
k = exp(-(-3:0.01:3).^2); k = k ./sum(k);

ACC = [ t rest+mag*conv(t<t_peak+t_width & t>t_peak-t_width, k, 'same').*[sin(f*t) sin(f*t+2) sin(f*t+4)] + noise*randn(size(t,1),3) ];

% GSR:
t = (0.92:1:t_max)';
rest = 2;
mag = 4.5;
t_peak = 285;
t_width = 70;
noise = 0.2;
k = exp(-(-3:0.1:3).^2); k = k ./sum(k);

GSR = [ t rest+mag*conv(t<t_peak+t_width & t>t_peak-t_width, k, 'same')+noise*randn(size(t)) ];

 
% TEMP (°C)
t = (27.65:60:t_max)';
rest = 36.8;
mag = 1.8;
noise = 0.05;

TEMP = [ t rest+mag*sin(0.5*pi*t./t_max).^2+noise*randn(size(t)) ];


% BATT (%)
t = (13.92:30:t_max)';
rest = 82.1;
mag = 4.2;
noise = 0.05;

BATT = [ t rest-mag*t./t_max+noise*randn(size(t)) ];

% HUMID (%)
t = (2.68:10:t_max)';
rest = 57;
mag = 0;
noise = 1;

HUMID = [ t rest-mag*t./t_max+noise*randn(size(t)) ];

% LUX (lumens / lx)
t = (7.38:15:t_max)';
rest = 451;
mag = 0;
noise = 120;

LUX = [ t rest-mag*t./t_max+noise*randn(size(t)) ];

% RSSI (decibel-milliwatt) dBm
t = (1.32:2:t_max)';
rest = 66;
mag = 5;
noise = 3;

RSSI = [ t rest-mag*t./t_max+noise*randn(size(t)) ];



clf
subplot (811); plot (ECG(:,1), ECG(:,2)); title ('ECG')
subplot (812); plot (ACC(:,1), ACC(:,2:end)); title ('ACC')
subplot (813); plot (GSR(:,1), GSR(:,2)); title ('GSR')
subplot (814); plot (TEMP(:,1), TEMP(:,2)); title ('TEMP')
subplot (815); plot (BATT(:,1), BATT(:,2)); title ('BATT')
subplot (816); plot (HUMID(:,1), HUMID(:,2)); title ('HUMID')
subplot (817); plot (LUX(:,1), LUX(:,2)); title ('LUX')
subplot (818); plot (RSSI(:,1), RSSI(:,2)); title ('RSSI')

pause;

function writeout (fid, label, values)
  for t = 1:size(values,1)
    if size(values,2)>2
      fprintf (fid, '%d %s %.4d %.4d %.4d\n', values(t,1), label, values(t,2:end))
    else
      fprintf (fid, '%d %s %.4d\n', values(t,1), label, values(t,2))
    end
  end
end


fid = fopen('__sensors.txt', 'w');
writeout (fid, 'ECG', ECG)
writeout (fid, 'ACC', ACC)
writeout (fid, 'GSR', GSR)
writeout (fid, 'TEMP', TEMP)
writeout (fid, 'BATT', BATT)
writeout (fid, 'HUMID', HUMID)
writeout (fid, 'LUX', LUX)
writeout (fid, 'RSSI', RSSI)
fclose (fid);

system ('mkdir -p data');
system ('sort -n < __sensors.txt > data/sensors.txt');
system ('rm -f __sensors.txt');

