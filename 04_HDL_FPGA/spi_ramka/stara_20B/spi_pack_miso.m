function f = spi_pack_miso(seq, v_acc, v_car, w_f, mu_f, w_r, mu_r)
% Ramka FPGA -> STM32 (MISO), 20 bajtow, bajt starszy pierwszy (big-endian):
%  0: 0x5A | 1: nr sekwencji | 2-3: v_acc sfix16_En11 | 4-5: v_car ufix16_En10
%  6-9: w_f ufix32_En24 | 10-11: mu_f sfix16_En14 | 12-15: w_r ufix32_En24
%  16-17: mu_r sfix16_En14 | 18: CRC8 bajtow 0..17 | 19: wypelnienie 0
% Ta funkcja odtwarza po stronie PC to, co zrobi FPGA (np. do testow).
r_vacc = int16(round(double(v_acc) * 2^11));
r_vcar = uint16(round(double(v_car) * 2^10));
r_wf   = uint32(round(double(w_f)   * 2^24));
r_muf  = int16(round(double(mu_f)   * 2^14));
r_wr   = uint32(round(double(w_r)   * 2^24));
r_mur  = int16(round(double(mu_r)   * 2^14));

f = zeros(20, 1, 'uint8');
f(1)     = uint8(hex2dec('5A'));
f(2)     = uint8(seq);
f(3:4)   = be16(typecast(r_vacc, 'uint16'));
f(5:6)   = be16(r_vcar);
f(7:10)  = be32(r_wf);
f(11:12) = be16(typecast(r_muf, 'uint16'));
f(13:16) = be32(r_wr);
f(17:18) = be16(typecast(r_mur, 'uint16'));
f(19)    = crc8_calc(f(1:18));
f(20)    = uint8(0);
end

function b = be16(x)
b = uint8([bitshift(x, -8); bitand(x, uint16(255))]);
end

function b = be32(x)
b = uint8([bitshift(x, -24); ...
           bitand(bitshift(x, -16), uint32(255)); ...
           bitand(bitshift(x, -8),  uint32(255)); ...
           bitand(x, uint32(255))]);
end
