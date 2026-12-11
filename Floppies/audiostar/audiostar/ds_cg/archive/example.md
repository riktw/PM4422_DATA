 mes 2,4,4
 exa nsources
nsources
 bss 32,0,1
 exa srcstores
srcstores
 bss 128,0,1
 exa typavtrace
typavtrace
 bss 32,0,1
 exa operators
operators
 bss 128,0,1
 exa aritoff
aritoff
 bss 32,0,1
 exa aritsens
aritsens
 bss 32,0,1
 exa dsplsens
dsplsens
 bss 32,0,1
 exa dspl8sens
dspl8sens
 bss 32,0,1
 exa aritbupd
aritbupd
 bss 32,0,1
 exa dsplbupd
dsplbupd
 bss 32,0,1
 exa expflag
expflag
 bss 4,0,1
 exa exptrace
exptrace
 bss 4,0,1
 exa oldc1pos
oldc1pos
 bss 4,0,1
 exa explen
explen
 bss 4,0,1
 exa aritupdate
aritupdate
 bss 4,0,1
 exa smoupdate
smoupdate
 bss 4,0,1
 exa expupdate
expupdate
 bss 4,0,1
 exp $aritini
 pro $aritini,4
 mes 3,-4,4,0,8
 mes 3
.52
 con '/usr/rob/brainbox/c/arit.c\000'
 mes 9,0
 fil .52
 lin 32
 zrl -4
5
 lin 32
 lol -4
 loc 8
 bge *2
 lin 34
 loc 1
 lae nsources
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lol -4
 loc 8
 rmi 4
 lae srcstores
 lol -4
 loc 4
 sli 4
 ads 4
 sti 4
 lni
 loc 0
 lae typavtrace
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 loc 1
 lae aritbupd
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 inl -4
 bra *5
2
 ret 0
 end 4
 exp $trarith
 pro $trarith,0
 mes 3
 mes 9,0
 fil .52
 lin 43
 loc 0
 cal $tracearithmetic
 fil .52
 lin 43
 asp 4
 ret 0
 end 0
 exp $normtrarith
 pro $normtrarith,0
 mes 3
 mes 9,0
 fil .52
 lin 48
 loc 1
 cal $tracearithmetic
 fil .52
 lin 48
 asp 4
 ret 0
 end 0
 exp $tracearithmetic
 pro $tracearithmetic,8
 mes 3,-8,4,0,23
 mes 3,0,4,0,1
 mes 3,-4,4,0,25
 mes 3
 mes 9,4
 fil .52
 lin 55
 lae mkbuf
 loe noperators
 loc 1
 sli 4
 loc 2
 adi 4
 ads 4
 loi 1
 loe ltrace
 adi 4
 loc 49
 sbi 4
 stl -8
 lni
 loe expflag
 zeq *3
 lol -8
 loe exptrace
 bne *3
 lni
 cal $compress
 fil .52
3
 lin 58
 lol 0
 zeq *4
 loc 3
 bra *5
4
 loc 1
5
 lae typavtrace
 lol -8
 loc 2
 sli 4
 ads 4
 sti 4
 lin 59
 zrl -4
8
 lin 59
 lol -4
 loe noperators
 bgt *7
 lin 61
 lae mkbuf
 lol -4
 loc 1
 sli 4
 ads 4
 loi 1
 loc 49
 sbi 4
 lae srcstores
 lol -8
 loc 4
 sli 4
 ads 4
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lol -4
 zne *9
 lni
 loc 43
 lae operators
 lol -8
 loc 4
 sli 4
 ads 4
 sti 4
 bra *6
9
 lin 65
 lae mkbuf
 lol -4
 loc 1
 sli 4
 dec
 ads 4
 loi 1
 dup 4
 lae operators
 lol -8
 loc 4
 sli 4
 ads 4
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 loc 43
 beq *6
 lni
 loc 2
 lae typavtrace
 lol -8
 loc 2
 sli 4
 ads 4
 sti 4
6
 lin 67
 inl -4
 bra *8
7
 lin 69
 loe noperators
 zne *12
 lin 71
 loc 0
 lae typavtrace
 lol -8
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lol -8
 cal $xfmktra
 fil .52
 lin 72
 asp 4
 lni
 zrl -4
15
 lin 73
 lol -4
 loc 8
 bge *12
 lin 75
 lol -4
 lol -8
 beq *13
 lae typavtrace
 lol -4
 loc 2
 sli 4
 ads 4
 loi 4
 zne *13
 lae srcstores
 lol -4
 loc 4
 sli 4
 ads 4
 loi 4
 lae mkbuf
 loi 1
 loc 49
 sbi 4
 bne *13
 lni
 loc 1
 lae typavtrace
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
13
 lin 77
 inl -4
 bra *15
12
 lin 78
 loe noperators
 inc
 lae nsources
 lol -8
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lol -8
 cal $eratncv
 fil .52
 lin 79
 asp 4
 lni
 loc 1
 lae aritbupd
 lol -8
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 loc 1
 ste aritupdate
 ret 0
 end 8
 exp $smooth
 pro $smooth,16
 mes 3,-4,4,0,14
 mes 3,-8,4,0,14
 mes 3,-12,4,0,13
 mes 3,-16,4,2,26
 mes 3
 mes 9,0
 fil .52
 lin 88
 cal $tmpseltrace
 fil .52
 lin 89
 loe mainstate
 loc 1
 bne *3
 lin 91
 loe expflag
 zeq *4
 loe acttrace
 loe exptrace
 bne *4
 lni
 lae expbuf
 stl -16
 bra *5
4
 lin 94
 lae aritbuf
 loe acttrace
 loc 11
 sli 4
 ads 4
 stl -16
5
 lin 95
 lil -16
 lol -16
 lof 4
 adi 4
 loc 2
 dvi 4
 stl -8
 lni
 zrl -12
8
 lin 96
 lol -12
 loc 510
 bge *7
 lin 98
 lil -16
 lol -16
 lof 4
 loc 1
 sli 4
 adi 4
 lol -16
 lof 8
 adi 4
 loc 4
 dvi 4
 stl -4
 lni
 lol -8
 sil -16
 lol -16
 adp 4
 stl -16
 lni
 lol -4
 stl -8
 lni
 inl -12
 bra *8
7
 lin 102
 lil -16
 lol -16
 lof 4
 adi 4
 loc 2
 dvi 4
 stl -4
 lni
 lol -8
 sil -16
 lol -16
 adp 4
 stl -16
 lni
 lol -4
 sil -16
 lni
 loc 1
 lae dsplbupd
 loe acttrace
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lae typavtrace
 loe acttrace
 loc 2
 sli 4
 ads 4
 loi 4
 zne *9
 lni
 loc 1
 lae typavtrace
 loe acttrace
 loc 2
 sli 4
 ads 4
 sti 4
9
 lin 108
 loc 1
 ste smoupdate
3
 lin 110
 cal $seltrace
 fil .52
 lin 110
 ret 0
 end 16
 exp $tglexpand
 pro $tglexpand,0
 mes 3
 mes 9,0
 fil .52
 lin 115
 cal $tmpseltrace
 fil .52
 lin 116
 loe mainstate
 loc 1
 bne *3
 loe trace8
 zne *3
 loe expflag
 zeq *4
 loe acttrace
 loe exptrace
 bne *3
4
 lin 118
 loe expflag
 zeq *5
 lni
 cal $compress
 fil .52
 lin 119
 bra *6
5
 lin 121
 cal $expand
 fil .52
6
 lin 122
 loc 1
 ste expupdate
3
 lin 124
 cal $seltrace
 fil .52
 lin 124
 ret 0
 end 0
 exp $expand
 pro $expand,28
 mes 3,-16,4,0,13
 mes 3,-12,4,0,13
 mes 3,-20,4,2,14
 mes 3,-24,4,2,13
 mes 3,-4,4,0,16
 mes 3,-8,4,0,13
 mes 3,-28,4,0,3
 mes 3
 mes 9,0
 fil .52
 lin 132
 loe c2pos
 loe c1pos
 sbi 4
 stl -8
 lni
 lol -8
 ste explen
 lni
 lae expbuf
 stl -20
 lni
 lae aritbuf
 loe acttrace
 loc 11
 sli 4
 ads 4
 loe c1pos
 loc 2
 sli 4
 ads 4
 stl -24
 lni
 zrl -28
 zrl -4
5
 lin 136
 lol -28
 loc 512
 bge *4
 lin 138
 lol -4
 loc 511
 dvi 4
 stl -12
 lni
 lol -4
 lol -4
 loc 511
 dvi 4
 loc 511
 mli 4
 sbi 4
 stl -16
 lni
 loc 511
 lol -16
 sbi 4
 lol -24
 lol -12
 loc 2
 sli 4
 ads 4
 loi 4
 mli 4
 lol -16
 lol -24
 lol -12
 inc
 loc 2
 sli 4
 ads 4
 loi 4
 mli 4
 adi 4
 loc 511
 dvi 4
 sil -20
 lol -20
 adp 4
 stl -20
 lni
 inl -28
 lol -8
 lol -4
 adi 4
 stl -4
 bra *5
4
 lin 142
 loe c1pos
 ste oldc1pos
 lni
 loc 1
 ste expflag
 lni
 loe acttrace
 ste exptrace
 lni
 loe acttrace
 cal $xexmarks
 fil .52
 lin 145
 asp 4
 lin 147
 cal $xmarks
 fil .52
 lin 149
 loc 0
 loc 1
 cal $poscsr
 fil .52
 lin 149
 asp 8
 lni
 loc 511
 loc 2
 cal $poscsr
 fil .52
 lin 150
 asp 8
 lni
 loc 1
 lae dsplbupd
 loe acttrace
 loc 2
 sli 4
 ads 4
 sti 4
 ret 0
 end 28
 exp $compress
 pro $compress,0
 mes 3
 mes 9,0
 fil .52
 lin 156
 loe c1pos
 cal $cvxfrexp
 fil .52
 lin 156
 asp 4
 lfr 4
 loc 1
 cal $poscsr
 fil .52
 lin 156
 asp 8
 lni
 loe c2pos
 cal $cvxfrexp
 fil .52
 lin 157
 asp 4
 lfr 4
 loc 2
 cal $poscsr
 fil .52
 lin 157
 asp 8
 lni
 loc 1
 lae dsplbupd
 loe exptrace
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 zre expflag
 lni
 loe exptrace
 cal $xexmarks
 fil .52
 lin 160
 asp 4
 lin 162
 cal $xmarks
 fil .52
 lin 162
 ret 0
 end 0
 exp $cvxfrexp
 pro $cvxfrexp,0
 mes 3,0,4,0,8
 mes 3
 mes 9,4
 fil .52
 lin 178
 lol 0
 loe explen
 mli 4
 loc 1
 sli 4
 loc 511
 dvi 4
 stl 0
 lni
 lol 0
 loc 2
 dvi 4
 lol 0
 loc 2
 rmi 4
 adi 4
 stl 0
 lni
 loe oldc1pos
 lol 0
 adi 4
 stl 0
 lni
 lol 0
 ret 4
 end 0
 exp $updarit
 pro $updarit,52
 mes 3,-52,4,0,4
 mes 3,-20,4,0,19
 mes 3,-8,4,2,23
 mes 3,-36,4,0,3
 mes 3,-44,4,0,3
 mes 3,-16,4,0,14
 mes 3,-40,4,0,2
 mes 3,-32,4,0,5
 mes 3,-24,4,0,16
 mes 3,-28,4,0,16
 mes 3,-12,4,0,21
 mes 3,-48,4,0,5
 mes 3,-4,4,2,35
 mes 3,0,4,0,9
 mes 3
 mes 9,4
 fil .52
 lin 186
 lae aritbuf
 lol 0
 loc 11
 sli 4
 ads 4
 stl -4
 lin 191
 zrl -12
5
 lin 191
 lol -12
 loc 512
 bge *4
 lni
 loc 0
 sil -4
 lol -4
 adp 4
 stl -4
 inl -12
 bra *5
4
 lin 193
 lae aritsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -16
 lni
 lae nsources
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -40
 lni
 lae typavtrace
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -36
 lni
 zrl -32
8
 lin 196
 lol -32
 lol -40
 bge *7
 lin 198
 lae srcstores
 lol 0
 loc 4
 sli 4
 ads 4
 lol -32
 loc 2
 sli 4
 ads 4
 loi 4
 stl -48
 lni
 lae stodspp
 lol -48
 loc 2
 sli 4
 ads 4
 loi 4
 adp 4
 stl -8
 lni
 lae stodspp
 lol -48
 loc 2
 sli 4
 ads 4
 loi 4
 adp 2052
 loi 2
 stl -20
 lni
 lol -20
 zne *9
 lni
 inl -20
9
 lin 203
 lae stodspp
 lol -48
 loc 2
 sli 4
 ads 4
 loi 4
 adp 2070
 loi 1
 loc 1
 bne *10
 lol -20
 loe exswplim
 ble *10
 lni
 loe exswplim
 stl -20
10
 lin 205
 lae stodspp
 lol -48
 loc 2
 sli 4
 ads 4
 loi 4
 lof 2060
 stl -52
 lni
 lae operators
 lol 0
 loc 4
 sli 4
 ads 4
 lol -32
 loc 2
 sli 4
 ads 4
 loi 4
 stl -44
 lni
 loc -2147483648
 stl -24
 lni
 loc 2147483647
 stl -28
 lin 210
 lae aritbuf
 lol 0
 loc 11
 sli 4
 ads 4
 stl -4
 lni
 lol -52
 lol -16
 bne *11
 lni
 zrl -12
14
 lin 212
 lol -12
 loc 512
 bge *6
 lin 214
 lol -44
 loc 43
 beq *16
 lol -36
 zne *15
16
 lin 215
 lol -8
 lol -8
 adp 4
 stl -8
 loi 4
 loc 8
 slu 4
 lol -20
 dvu 4
 lil -4
 adi 4
 sil -4
 bra *17
15
 lin 217
 lil -4
 lol -8
 lol -8
 adp 4
 stl -8
 loi 4
 loc 8
 slu 4
 lol -20
 dvu 4
 sbi 4
 sil -4
17
 lin 218
 lol -12
 loc 51
 ble *18
 lin 220
 lil -4
 lol -24
 ble *19
 lni
 lil -4
 stl -24
19
 lin 222
 lil -4
 lol -28
 bge *18
 lni
 lil -4
 stl -28
18
 lin 225
 lol -4
 adp 4
 stl -4
 lni
 inl -12
 bra *14
11
 lin 228
 zrl -12
24
 lin 228
 lol -12
 loc 512
 bge *6
 lin 230
 lol -44
 loc 43
 beq *26
 lol -36
 zne *25
26
 lin 231
 lol -8
 lol -8
 adp 4
 stl -8
 loi 4
 loc 8
 slu 4
 lol -20
 dvu 4
 lol -52
 mlu 4
 lol -16
 dvi 4
 lil -4
 adi 4
 sil -4
 bra *27
25
 lin 233
 lil -4
 lol -8
 lol -8
 adp 4
 stl -8
 loi 4
 loc 8
 slu 4
 lol -20
 dvu 4
 lol -52
 mlu 4
 lol -16
 dvi 4
 sbi 4
 sil -4
27
 lin 234
 lol -12
 loc 51
 ble *28
 lin 236
 lil -4
 lol -24
 ble *29
 lni
 lil -4
 stl -24
29
 lin 238
 lil -4
 lol -28
 bge *28
 lni
 lil -4
 stl -28
28
 lin 241
 lol -4
 adp 4
 stl -4
 lni
 inl -12
 bra *24
6
 lin 243
 inl -32
 bra *8
7
 lin 244
 lol -24
 lol -28
 adi 4
 loc 2
 dvi 4
 lae aritoff
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 loc 0
 lae aritbupd
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 ret 0
 end 52
 exp $newarit
 pro $newarit,4
 mes 3,-4,4,0,4
 mes 3
 mes 9,0
 fil .52
 lin 252
 loe ltrace
 stl -4
5
 lin 252
 lol -4
 loe htrace
 bgt *2
 lni
 loc 1
 lae aritbupd
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 inl -4
 bra *5
2
 ret 0
 end 4
 exp $newdspl
 pro $newdspl,4
 mes 3,-4,4,0,4
 mes 3
 mes 9,0
 fil .52
 lin 260
 loe ltrace
 stl -4
5
 lin 260
 lol -4
 loe htrace
 bgt *2
 lni
 loc 1
 lae dsplbupd
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 inl -4
 bra *5
2
 ret 0
 end 4
 exp $newtrbufs
 pro $newtrbufs,4
 mes 3,-4,4,0,4
 mes 3
 mes 9,0
 fil .52
 lin 268
 zrl -4
5
 lin 268
 lol -4
 loc 8
 bge *2
 lni
 loc 1
 lae dsplbupd
 lol -4
 loc 2
 sli 4
 ads 4
 sti 4
 inl -4
 bra *5
2
 ret 0
 end 4
 exp $dsplari
 pro $dsplari,4
 mes 3,-4,4,0,13
 mes 3
 mes 9,0
 fil .52
 lin 276
 cal $nwarisens
 fil .52
 lin 277
 loe ltrace
 stl -4
5
 lin 277
 lol -4
 loe htrace
 bgt *4
 lin 279
 lae aritbupd
 lol -4
 loc 2
 sli 4
 ads 4
 loi 4
 zeq *6
 lin 281
 lol -4
 cal $updarit
 fil .52
 lin 281
 asp 4
 lni
 lol -4
 cal $upddsp
 fil .52
 lin 282
 asp 4
 bra *7
6
 lin 284
 lae dsplbupd
 lol -4
 loc 2
 sli 4
 ads 4
 loi 4
 zeq *7
 lni
 lol -4
 cal $upddsp
 fil .52
 lin 285
 asp 4
7
 lin 286
 loe trace8
 zeq *9
 lol -4
 loc 3
 ble *9
 lni
 loe bgndscr
 cal $wrdots
 fil .52
 lin 287
 asp 4
9
 lin 289
 lae screenheight
 loe traconfig
 loc 1
 sli 4
 ads 4
 loi 2
 loc 2
 loc 4
 cii
 lae nvdivs
 loe traconfig
 ads 4
 loi 1
 dvi 4
 loc 1
 lae traceoff
 loe traconfig
 loc 4
 sli 4
 ads 4
 lol -4
 loe ltrace
 sbi 4
 loc 1
 sli 4
 ads 4
 loi 2
 loc 2
 loc 4
 cii
 lae dspbuf
 lol -4
 loc 9
 sli 4
 ads 4
 loc 511
 loc 0
 cal $wtrace
 fil .52
 lin 289
 asp 24
 lni
 loe trace8
 zeq *10
 lol -4
 loc 3
 ble *10
 lni
 loe bgndscr
 cal $wrsolid
 fil .52
 lin 291
 asp 4
10
 lin 292
 loe mainstate
 loc 1
 bne *3
 loe supimp
 zne *3
 lni
 lol -4
 cal $posmarkers
 fil .52
 lin 293
 asp 4
3
 lin 294
 inl -4
 bra *5
4
 lin 295
 loe mainstate
 loc 1
 bne *2
 loe supimp
 zne *2
 lni
 cal $wramarkers
 fil .52
 lin 296
2
 ret 0
 end 4
 exp $nwarisens
 pro $nwarisens,4
 mes 3,-4,4,0,4
 mes 3
 mes 9,0
 fil .52
 lin 303
 zrl -4
5
 lin 303
 lol -4
 loc 8
 bge *2
 lni
 lol -4
 cal $arisens
 fil .52
 lin 304
 asp 4
 inl -4
 bra *5
2
 ret 0
 end 4
 exp $arisens
 pro $arisens,20
 mes 3,-8,4,0,3
 mes 3,-16,4,0,3
 mes 3,-4,4,0,3
 mes 3,-12,4,0,5
 mes 3,0,4,0,9
 mes 3
 mes 9,4
 fil .52
 lin 312
 lae dsplsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 lae dspl8sens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 beq *3
 lni
 loc 1
 lal -17
 sti 1
 bra *4
3
 lin 315
 loc 0
 lal -17
 sti 1
4
 lin 316
 lol 0
 cal $estabsensmax
 fil .52
 lin 316
 asp 4
 lfr 4
 stl -8
 lni
 lol -8
 lae aritsens
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 lol -8
 loc 1000
 mli 4
 lae trgain
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 dvi 4
 stl -12
 lni
 lol -12
 lae dsplsens
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 loe trace8
 zeq *5
 lin 322
 lol 0
 loc 4
 adi 4
 loc 8
 rmi 4
 stl -4
 lni
 lol -4
 cal $estabsensmax
 fil .52
 lin 323
 asp 4
 lfr 4
 loc 1000
 mli 4
 lae trgain
 lol -4
 loc 2
 sli 4
 ads 4
 loi 4
 dvi 4
 stl -16
 lni
 lol -16
 lol -12
 ble *5
 lin 326
 lol -16
 stl -12
 lni
 loc 1
 lal -17
 sti 1
5
 lin 330
 lol -12
 lae dspl8sens
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 lin 338
 lal -17
 loi 1
 zeq *2
 lin 340
 loc 1
 lae dsplbupd
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 lni
 loc 1
 ste aritupdate
2
 ret 0
 end 20
 exp $upddsp
 pro $upddsp,56
 mes 3,-24,4,2,14
 mes 3,-28,4,0,6
 mes 3,-32,4,0,4
 mes 3,-8,4,2,15
 mes 3,-40,4,0,2
 mes 3,-36,4,0,2
 mes 3,-48,4,0,2
 mes 3,-44,4,0,2
 mes 3,-20,4,0,12
 mes 3,-16,4,0,12
 mes 3,-52,4,0,4
 mes 3,-4,4,0,13
 mes 3,-12,4,0,24
 mes 3,0,4,0,11
 mes 3
 mes 9,4
 fil .52
 lin 353
 loe expflag
 zeq *3
 lol 0
 loe exptrace
 bne *3
 lni
 lae expbuf
 stl -8
 bra *4
3
 lin 356
 lae aritbuf
 lol 0
 loc 11
 sli 4
 ads 4
 stl -8
4
 lin 357
 lae dspbuf
 lol 0
 loc 9
 sli 4
 ads 4
 stl -24
 lni
 lae nsources
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -16
 lni
 lae typavtrace
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -20
 lni
 lae trgain
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -44
 lni
 lol -44
 stl -28
 lni
 loc 0
 lal -53
 sti 1
 lin 367
 loe trace8
 zeq *5
 lin 369
 lol 0
 loc 4
 adi 4
 loc 8
 rmi 4
 stl -52
 lni
 lae aritsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 stl -36
 lni
 lae aritsens
 lol -52
 loc 2
 sli 4
 ads 4
 loi 4
 stl -40
 lni
 lae trgain
 lol -52
 loc 2
 sli 4
 ads 4
 loi 4
 stl -48
 lni
 lae dsplsens
 lol -52
 loc 2
 sli 4
 ads 4
 loi 4
 lae dsplsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 ble *5
 lin 375
 loc 1
 lal -53
 sti 1
 lni
 lol -36
 lol -48
 mli 4
 stl -28
 lni
 lol -40
 stl -32
7
 lin 378
 lol -28
 loc 10000
 ble *5
 lin 380
 lol -28
 loc 10
 dvi 4
 stl -28
 lni
 lol -32
 loc 10
 dvi 4
 stl -32
 bra *7
5
 lin 385
 zrl -4
11
 lin 385
 lol -4
 loc 512
 bge *10
 lin 387
 lol -8
 lol -8
 adp 4
 stl -8
 loi 4
 lae aritoff
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 sbi 4
 lol -28
 mli 4
 stl -12
 lni
 lal -53
 loi 1
 zeq *12
 lni
 lol -12
 lol -32
 dvi 4
 stl -12
12
 lin 390
 lol -12
 loc 8
 sri 4
 stl -12
 lni
 lol -20
 loc 3
 bne *13
 lni
 lol -12
 lol -16
 dvi 4
 stl -12
13
 lin 393
 loc 128
 lol -12
 adi 4
 stl -12
 lni
 lol -12
 loc 255
 ble *14
 lni
 loc 255
 stl -12
14
 lin 396
 lol -12
 zge *15
 lni
 zrl -12
15
 lin 398
 lol -12
 lol -24
 sti 1
 lol -24
 adp 1
 stl -24
 lni
 inl -4
 bra *11
10
 lin 400
 loc 0
 lae dsplbupd
 lol 0
 loc 2
 sli 4
 ads 4
 sti 4
 ret 0
 end 56
 exp $arixampli
 pro $arixampli,8
 mes 3,-4,4,2,3
 mes 3,4,4,0,1
 mes 3,-8,4,0,8
 mes 3,0,4,0,6
 mes 3
 mes 9,8
 fil .52
 lin 407
 loe expflag
 zeq *3
 lol 0
 loe exptrace
 bne *3
 lni
 lae expbuf
 stl -4
 bra *4
3
 lin 410
 lae aritbuf
 lol 0
 loc 11
 sli 4
 ads 4
 stl -4
4
 lin 411
 lol -4
 lol 4
 loc 2
 sli 4
 ads 4
 loi 4
 lae aritoff
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 sbi 4
 loc 1000
 mli 4
 stl -8
 lni
 lae typavtrace
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 loc 3
 bne *5
 lni
 lol -8
 lae nsources
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 dvi 4
 stl -8
5
 lin 414
 lol -8
 loc 8
 sri 4
 lae aritsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 mli 4
 loc 6
 sri 4
 stl -8
 lin 416
 loe annotation
 loc 1
 bne *6
 lni
 lol -8
 ngi 4
 stl -8
6
 lin 418
 lol -8
 ret 4
 end 8
 exp $trdsplsens
 pro $trdsplsens,0
 mes 3,0,4,0,2
 mes 3
 mes 9,4
 fil .52
 lin 423
 loe trace8
 zeq *3
 lae dspl8sens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
 bra *1
3
 lae dsplsens
 lol 0
 loc 2
 sli 4
 ads 4
 loi 4
1
 ret 4
 end 0
 mes 4,423,'/usr/rob/brainbox/c/arit.c'
