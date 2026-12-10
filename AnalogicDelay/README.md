# Analogic Delay Remake
A from-scratch Mac re-creation (VST3 + AU) of the freeware tape delay "Analogic Delay" 1.2
(echochamber.ch / interruptor.ch). Not the original code: the original DLL is packed and no source
exists, so this is built from its readme and screenshot. It is not endorsed by the original authors;
do not redistribute it under the original name, and respect the original license (no selling).
Controls: Groove (x0.5..x1.5 of the note length, 50 = exact sync), Note (1/4, 1/8., 1/8, 1/16),
Feedback, Mix, High Cut, Low Cut, Flutter rate/int, LFO rate/int, Smooth (delay-time glide).
Tempo comes from the host. Tune the sound in Source/TapeDelayDSP.h.
Test without JUCE: g++ -std=c++17 -O2 test/delay_test.cpp -o t && ./t
