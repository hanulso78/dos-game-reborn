
;----------------------------------------------------------------------------
sub_0100:
    0100  cli                                         
    0101  mov ax, 0x8e68                              
    0104  add ax, 0x10                                
    0107  mov cl, 4                                   
    0109  shr ax, cl                                  
    010B  mov bx, cs                                  
    010D  add ax, bx                                  
    010F  mov ds, ax                                  
    0111  mov ss, ax                                  
    0113  mov bx, 0x1000                              
    0116  sub bx, ax                                  
    0118  test bx, 0xf000                             
    011C  jne L_0124                                  
    011E  mov cl, 4                                   
    0120  shl bx, cl                                  
    0122  jmp L_0127                                  
L_0124:
    0124  mov bx, 0xfff0                              
L_0127:
    0127  mov sp, bx                                  
    0129  sti                                         
    012A  mov word ptr [0], bx                        
    012E  mov ax, 0x51a0                              
    0131  mov word ptr [2], ax                        
    0134  push es                                     
    0135  xor ax, ax                                  
    0137  push ax                                     
    0138  mov bp, sp                                  
    013A  mov si, 0x80                                
    013D  mov cl, 0                                   
    013F  inc si                                      
    0140  xor ch, ch                                  
    0142  mov bx, cx                                  
    0144  add bx, 4                                   
    0147  and bx, 0xfffe                              
    014B  sub sp, bx                                  
    014D  mov di, sp                                  
    014F  mov byte ptr [di], 0x63                     
    0152  inc di                                      
    0153  jcxz L_0161                                 
    0155  mov byte ptr [di], 0x20                     
    0158  inc di                                      
    0159  mov al, 0x20                                
    015B  mov byte ptr [di], al                       
    015D  inc si                                      
    015E  inc di                                      
    015F  loop 0x159                                  
L_0161:
    0161  xor ax, ax                                  
    0163  mov byte ptr [di], al                       
    0165  mov ax, ds                                  
    0167  mov es, ax                                  
    0169  mov ax, sp                                  
    016B  push ax                                     
    016C  call sub_017B                               
    016F  mov sp, bp                                  
    0171  retf                                        

;----------------------------------------------------------------------------
sub_0172:
    0172  mov ax, word ptr [0]                        
    0175  sub ax, 4                                   
    0178  mov sp, ax                                  
    017A  retf                                        

;----------------------------------------------------------------------------
sub_017B:
    017B  push bp                                     
    017C  sub sp, 4                                   
    017F  mov bp, sp                                  
L_0181:
    0181  mov si, word ptr [bp + 8]                   
    0184  mov al, byte ptr [si]                       
    0186  xor ah, ah                                  
    0188  inc ax                                      
    0189  mov di, ax                                  
    018B  mov al, byte ptr [di + 0x509a]              
    018F  xor ah, ah                                  
    0191  and ax, 8                                   
    0194  je L_019B                                   
    0196  inc word ptr [bp + 8]                       
    0199  jmp L_0181                                  
L_019B:
    019B  mov si, word ptr [bp + 8]                   
    019E  mov al, byte ptr [si]                       
    01A0  xor ah, ah                                  
    01A2  test ax, ax                                 
    01A4  je L_020D                                   
    01A6  cmp word ptr [4], 0x20                      
    01AB  jge L_020D                                  
    01AD  mov ax, word ptr [4]                        
    01B0  inc word ptr [4]                            
    01B4  shl ax, 1                                   
    01B6  mov di, ax                                  
    01B8  mov ax, si                                  
    01BA  mov word ptr [di + 6], ax                   
L_01BE:
    01BE  mov si, word ptr [bp + 8]                   
    01C1  mov al, byte ptr [si]                       
    01C3  xor ah, ah                                  
    01C5  test ax, ax                                 
    01C7  mov word ptr [bp], ax                       
    01CA  je L_01DF                                   
    01CC  inc ax                                      
    01CD  mov di, ax                                  
    01CF  mov al, byte ptr [di + 0x509a]              
    01D3  xor ah, ah                                  
    01D5  and ax, 8                                   
    01D8  jne L_01DF                                  
    01DA  inc word ptr [bp + 8]                       
    01DD  jmp L_01BE                                  
L_01DF:
    01DF  mov si, word ptr [bp + 8]                   
    01E2  mov al, byte ptr [si]                       
    01E4  xor ah, ah                                  
    01E6  test ax, ax                                 
    01E8  je L_020D                                   
    01EA  mov si, word ptr [bp + 8]                   
    01ED  inc word ptr [bp + 8]                       
    01F0  mov byte ptr [si], 0                        
L_01F3:
    01F3  mov si, word ptr [bp + 8]                   
    01F6  mov al, byte ptr [si]                       
    01F8  xor ah, ah                                  
    01FA  inc ax                                      
    01FB  mov di, ax                                  
    01FD  mov al, byte ptr [di + 0x509a]              
    0201  xor ah, ah                                  
    0203  and ax, 8                                   
    0206  je L_019B                                   
    0208  inc word ptr [bp + 8]                       
    020B  jmp L_01F3                                  
L_020D:
    020D  mov ax, 6                                   
    0210  push ax                                     
    0211  push word ptr [4]                           
    0215  call sub_82A6                               
    0218  mov sp, bp                                  
    021A  xor ax, ax                                  
    021C  push ax                                     
    021D  call sub_8C6D                               
    0220  mov sp, bp                                  
    0222  add sp, 4                                   
    0225  pop bp                                      
    0226  ret                                         

;----------------------------------------------------------------------------
sub_0227:
    0227  push bp                                     
    0228  sub sp, 2                                   
    022B  mov bp, sp                                  
    022D  mov ax, word ptr [bp + 6]                   
    0230  test ax, ax                                 
    0232  jns L_0237                                  
    0234  neg word ptr [bp + 6]                       
L_0237:
    0237  mov ax, word ptr [bp + 6]                   
    023A  add sp, 2                                   
    023D  pop bp                                      
    023E  ret                                         

;----------------------------------------------------------------------------
sub_023F:
    023F  push bp                                     
    0240  sub sp, 6                                   
    0243  mov bp, sp                                  
    0245  mov word ptr [bp + 2], 0                    
L_024A:
    024A  mov ax, word ptr [bp + 2]                   
    024D  cmp ax, word ptr [bp + 0xa]                 
    0250  jge L_0267                                  
    0252  mov word ptr [bp + 4], 0                    
L_0257:
    0257  cmp word ptr [bp + 4], 0x64                 
    025B  jge L_0262                                  
    025D  inc word ptr [bp + 4]                       
    0260  jmp L_0257                                  
L_0262:
    0262  inc word ptr [bp + 2]                       
    0265  jmp L_024A                                  
L_0267:
    0267  add sp, 6                                   
    026A  pop bp                                      
    026B  ret                                         

;----------------------------------------------------------------------------
sub_026C:
    026C  mov ax, 0x45                                
    026F  ret                                         
    0270  db 81, 00, E8, 7E, 00, 72, 11, E8, 79, 00, 72, 0C, E8, 74, 00, 72
    0280  db 07, B8, 45, 00, 07, 17, 5D, C3, B8, 00, 00, 07, 17, 5D, C3

;----------------------------------------------------------------------------
sub_028F:
    028F  ret                                         
    0290  db 16, 06, C6, 06, 47, 02, 03, 8C, D8, 8E, C0, B4, 02, B2, 00, B6
    02A0  db 00, B5, 27, B1, 01, B0, 01, BB, 46, 00, CD, 13, 73, 06, FE, 0E
    02B0  db 47, 02, 75, E3, 07, 17, 5D, C3

;----------------------------------------------------------------------------
sub_02B8:
    02B8  ret                                         
    02B9  db 16, 06, C6, 06, 47, 02, 03, 8C, D8, 8E, C0, B4, 04, B2, 00, B6
    02C9  db 00, B5, 27, B1, 01, B0, 01, CD, 13, 8C, D8, 8E, C0, B4, 03, B2
    02D9  db 00, B6, 00, B5, 27, B1, 01, B0, 01, BB, 46, 00, CD, 13, 73, 06
    02E9  db FE, 0E, 47, 02, 75, D1, 07, 17, 5D, C3, E8, 2B, 00, 73, 27, 80
    02F9  db 3E, 46, 00, 0E, 75, 20, B8, 40, 00, 8E, C0, 26, 80, 3E, 42, 00
    0309  db 40, 75, 13, 26, 80, 3E, 43, 00, 20, 75, 0B, 26, 80, 3E, 44, 00
    0319  db 20, 75, 03, 0A, C0, C3, F9, C3, 8C, D8, 8E, C0, B4, 02, B2, 00
    0329  db B6, 00, B5, 27, B1, 02, B0, 01, BB, 46, 00, CD, 13, C3, 00, 00

;----------------------------------------------------------------------------
sub_0339:
    0339  mov ax, ds                                  
    033B  mov word ptr cs:[0x337], ax                 
    033F  push ds                                     
    0340  mov ax, 0                                   
    0343  mov ds, ax                                  
    0345  mov di, 0x20                                
    0348  mov ax, word ptr [di]                       
    034A  mov bx, word ptr [di + 2]                   
    034D  mov cx, 0x397                               
    0350  mov dx, cs                                  
    0352  cli                                         
    0353  mov word ptr [di], cx                       
    0355  mov word ptr [di + 2], dx                   
    0358  sti                                         
    0359  pop ds                                      
    035A  mov word ptr [0x251], ax                    
    035D  mov word ptr [0x253], bx                    
    0361  push ds                                     
    0362  mov ax, 0x40                                
    0365  mov ds, ax                                  
    0367  and byte ptr [0x3f], 0xf0                   
    036C  mov al, 0xc                                 
    036E  mov dx, 0x3f2                               
    0371  out dx, al                                  
    0372  pop ds                                      
    0373  ret                                         

;----------------------------------------------------------------------------
sub_0374:
    0374  mov ax, 0xffff                              
    0377  mov dx, 0x40                                
    037A  out dx, al                                  
    037B  mov al, ah                                  
    037D  out dx, al                                  
    037E  mov ax, word ptr [0x251]                    
    0381  mov bx, word ptr [0x253]                    
    0385  mov di, 0x20                                
    0388  push ds                                     
    0389  mov cx, 0                                   
    038C  mov ds, cx                                  
    038E  cli                                         
    038F  mov word ptr [di], ax                       
    0391  mov word ptr [di + 2], bx                   
    0394  sti                                         
    0395  pop ds                                      
    0396  ret                                         

;----------------------------------------------------------------------------
sub_0397:
    0397  sti                                         
    0398  push ax                                     
    0399  push cx                                     
    039A  push dx                                     
    039B  push ds                                     
    039C  push es                                     
    039D  cld                                         
    039E  mov ax, word ptr cs:[0x337]                 
    03A2  mov ds, ax                                  
    03A4  mov es, ax                                  
    03A6  cmp word ptr [0x248], 0                     
    03AB  je L_03CE                                   
    03AD  cmp word ptr [0x248], 1                     
    03B2  je L_03BE                                   
    03B4  mov dx, 0x61                                
    03B7  in al, dx                                   
    03B8  xor al, 2                                   
    03BA  out dx, al                                  
    03BB  jmp L_03CE                                  
    03BD  db 90
L_03BE:
    03BE  mov cx, word ptr [0x24f]                    
    03C2  mov dx, 0x61                                
    03C5  in al, dx                                   
    03C6  or al, 2                                    
    03C8  out dx, al                                  
    03C9  loop 0x3c9                                  
    03CB  and al, 0xfd                                
    03CD  out dx, al                                  
L_03CE:
    03CE  mov ax, word ptr [0x24a]                    
    03D1  add word ptr [0x24c], ax                    
    03D5  jae L_03EA                                  
    03D7  inc byte ptr [0x24e]                        
    03DB  push di                                     
    03DC  push si                                     
    03DD  push dx                                     
    03DE  push cx                                     
    03DF  push bx                                     
    03E0  push ax                                     
    03E1  call sub_7227                               
    03E4  pop ax                                      
    03E5  pop bx                                      
    03E6  pop cx                                      
    03E7  pop dx                                      
    03E8  pop si                                      
    03E9  pop di                                      
L_03EA:
    03EA  mov al, 0x20                                
    03EC  out 0x20, al                                
    03EE  pop es                                      
    03EF  pop ds                                      
    03F0  pop dx                                      
    03F1  pop cx                                      
    03F2  pop ax                                      
    03F3  iret                                        

;----------------------------------------------------------------------------
sub_03F4:
    03F4  push bp                                     
    03F5  mov bp, sp                                  
    03F7  call sub_03FC                               
    03FA  pop bp                                      
    03FB  ret                                         

;----------------------------------------------------------------------------
sub_03FC:
    03FC  call sub_0418                               
    03FF  jne L_040E                                  
    0401  call sub_0429                               
    0404  mov si, 0x263                               
    0407  call sub_0456                               
    040A  mov ax, 0xffff                              
    040D  ret                                         
L_040E:
    040E  mov si, 0x322                               
    0411  call sub_0456                               
    0414  mov ax, 0                                   
    0417  ret                                         

;----------------------------------------------------------------------------
sub_0418:
    0418  push ds                                     
    0419  mov ax, 0xb800                              
    041C  mov ds, ax                                  
    041E  mov al, 0x55                                
    0420  mov byte ptr [0], al                        
    0423  cmp al, byte ptr [0]                        
    0427  pop ds                                      
    0428  ret                                         

;----------------------------------------------------------------------------
sub_0429:
    0429  call sub_048A                               
    042C  mov ax, 4                                   
    042F  int 0x10                                    
    0431  mov ah, 0xb                                 
    0433  mov bx, 0x100                               
    0436  int 0x10                                    
    0438  nop                                         
    0439  nop                                         
    043A  nop                                         
    043B  nop                                         
    043C  nop                                         
    043D  nop                                         
    043E  nop                                         
    043F  nop                                         
    0440  nop                                         
    0441  nop                                         
    0442  nop                                         
    0443  nop                                         
    0444  mov dx, 0x3d9                               
    0447  mov al, 0x20                                
    0449  out dx, al                                  
    044A  mov byte ptr [0x3b5], al                    
    044D  mov al, 0                                   
    044F  call sub_04B9                               
    0452  dec word ptr [bp + di]                      
    0455  ret                                         

;----------------------------------------------------------------------------
sub_0456:
    0456  push es                                     
    0457  mov ax, 0x40                                
    045A  mov es, ax                                  
    045C  mov al, byte ptr es:[0x10]                  
    0460  pop es                                      
    0461  and al, 0x30                                
    0463  cmp al, 0x30                                
    0465  je L_0468                                   
    0467  ret                                         
L_0468:
    0468  mov cx, 0x2000                              
    046B  mov ah, 1                                   
    046D  int 0x10                                    
    046F  mov bx, 0                                   
    0472  mov al, byte ptr [si]                       
    0474  cmp al, 0x24                                
    0476  je L_0481                                   
    0478  mov ah, 0xe                                 
    047A  push si                                     
    047B  int 0x10                                    
    047D  pop si                                      
    047E  inc si                                      
    047F  jmp L_0468                                  
L_0481:
    0481  ret                                         

;----------------------------------------------------------------------------
sub_0482:
    0482  push bp                                     
    0483  mov bp, sp                                  
    0485  call sub_048A                               
    0488  pop bp                                      
    0489  ret                                         

;----------------------------------------------------------------------------
sub_048A:
    048A  call sub_050B                               
    048D  push dx                                     
    048E  push ax                                     
    048F  mov dx, 0x3d8                               
    0492  mov al, 2                                   
    0494  out dx, al                                  
    0495  pop ax                                      
    0496  pop dx                                      
    0497  ret                                         

;----------------------------------------------------------------------------
sub_0498:
    0498  push bp                                     
    0499  mov bp, sp                                  
    049B  call sub_04A0                               
    049E  pop bp                                      
    049F  ret                                         

;----------------------------------------------------------------------------
sub_04A0:
    04A0  call sub_050B                               
    04A3  push dx                                     
    04A4  push ax                                     
    04A5  mov dx, 0x3d8                               
    04A8  mov al, 0xa                                 
    04AA  out dx, al                                  
    04AB  pop ax                                      
    04AC  pop dx                                      
    04AD  ret                                         

;----------------------------------------------------------------------------
sub_04AE:
    04AE  push bp                                     
    04AF  mov bp, sp                                  
    04B1  mov al, byte ptr [bp + 4]                   
    04B4  call sub_04B9                               
    04B7  pop bp                                      
    04B8  ret                                         

;----------------------------------------------------------------------------
sub_04B9:
    04B9  and al, 3                                   
    04BB  mov cl, 2                                   
    04BD  mov dl, al                                  
    04BF  shl al, cl                                  
    04C1  or dl, al                                   
    04C3  shl al, cl                                  
    04C5  or dl, al                                   
    04C7  shl al, cl                                  
    04C9  or dl, al                                   
    04CB  mov dh, dl                                  
    04CD  call sub_048A                               
    04D0  push ds                                     
    04D1  mov ax, 0xb800                              
    04D4  mov ds, ax                                  
    04D6  mov bx, 0                                   
    04D9  mov cx, 0x2000                              
    04DC  mov word ptr [bx], dx                       
    04DE  inc bx                                      
    04DF  inc bx                                      
    04E0  loop 0x4dc                                  
    04E2  pop ds                                      
    04E3  call sub_04A0                               
    04E6  ret                                         

;----------------------------------------------------------------------------
sub_04E7:
    04E7  push bp                                     
    04E8  mov bp, sp                                  
    04EA  mov bl, byte ptr [bp + 4]                   
    04ED  call sub_04F2                               
    04F0  pop bp                                      
    04F1  ret                                         

;----------------------------------------------------------------------------
sub_04F2:
    04F2  and bl, 1                                   
    04F5  mov cl, 5                                   
    04F7  shl bl, cl                                  
    04F9  mov al, byte ptr [0x3b5]                    
    04FC  and al, 0xdf                                
    04FE  or al, bl                                   
    0500  mov byte ptr [0x3b5], al                    
    0503  call sub_050B                               
    0506  mov dx, 0x3d9                               
    0509  out dx, al                                  
    050A  ret                                         

;----------------------------------------------------------------------------
sub_050B:
    050B  cmp byte ptr [0x3b3], 0                     
    0510  jne L_0513                                  
    0512  ret                                         
L_0513:
    0513  push dx                                     
    0514  push ax                                     
    0515  mov dx, 0x3da                               
L_0518:
    0518  in al, dx                                   
    0519  test al, 8                                  
    051B  je L_0518                                   
    051D  pop ax                                      
    051E  pop dx                                      
    051F  ret                                         

;----------------------------------------------------------------------------
sub_0520:
    0520  push bp                                     
    0521  mov bp, sp                                  
    0523  mov bl, byte ptr [bp + 4]                   
    0526  call sub_052B                               
    0529  pop bp                                      
    052A  ret                                         

;----------------------------------------------------------------------------
sub_052B:
    052B  and bl, 0xf                                 
    052E  mov al, byte ptr [0x3b5]                    
    0531  and al, 0xf0                                
    0533  or al, bl                                   
    0535  mov byte ptr [0x3b5], al                    
    0538  call sub_050B                               
    053B  mov dx, 0x3d9                               
    053E  out dx, al                                  
    053F  ret                                         

;----------------------------------------------------------------------------
sub_0540:
    0540  push bp                                     
    0541  mov bp, sp                                  
    0543  mov al, byte ptr [bp + 4]                   
    0546  mov byte ptr [0x3b3], al                    
    0549  pop bp                                      
    054A  ret                                         

;----------------------------------------------------------------------------
sub_054B:
    054B  push bp                                     
    054C  mov bp, sp                                  
    054E  mov bl, byte ptr [bp + 4]                   
    0551  call sub_0556                               
    0554  pop bp                                      
    0555  ret                                         

;----------------------------------------------------------------------------
sub_0556:
    0556  or bl, bl                                   
    0558  je L_056A                                   
    055A  mov al, byte ptr [0x3b5]                    
    055D  or al, 0x10                                 
    055F  mov byte ptr [0x3b5], al                    
    0562  call sub_050B                               
    0565  mov dx, 0x3d9                               
    0568  out dx, al                                  
    0569  ret                                         
L_056A:
    056A  mov al, byte ptr [0x3b5]                    
    056D  and al, 0xef                                
    056F  mov byte ptr [0x3b5], al                    
    0572  call sub_050B                               
    0575  mov dx, 0x3d9                               
    0578  out dx, al                                  
    0579  ret                                         

;----------------------------------------------------------------------------
sub_057A:
    057A  push bp                                     
    057B  mov bp, sp                                  
    057D  mov bx, word ptr [bp + 4]                   
    0580  mov cx, word ptr [bp + 6]                   
    0583  mov al, byte ptr [bp + 8]                   
    0586  and al, 3                                   
    0588  mov byte ptr [0x3b6], al                    
    058B  mov byte ptr [0x3b4], 0                     
    0590  call sub_05B0                               
    0593  pop bp                                      
    0594  ret                                         

;----------------------------------------------------------------------------
sub_0595:
    0595  push bp                                     
    0596  mov bp, sp                                  
    0598  mov bx, word ptr [bp + 4]                   
    059B  mov cx, word ptr [bp + 6]                   
    059E  mov al, byte ptr [bp + 8]                   
    05A1  and al, 3                                   
    05A3  mov byte ptr [0x3b6], al                    
    05A6  mov byte ptr [0x3b4], 0xff                  
    05AB  call sub_05B0                               
    05AE  pop bp                                      
    05AF  ret                                         

;----------------------------------------------------------------------------
sub_05B0:
    05B0  call sub_05C3                               
    05B3  jb L_05B9                                   
    05B5  mov ax, 0                                   
    05B8  ret                                         
L_05B9:
    05B9  call sub_05CF                               
    05BC  call sub_05EB                               
    05BF  mov ax, 0xffff                              
    05C2  ret                                         

;----------------------------------------------------------------------------
sub_05C3:
    05C3  cmp bx, 0x140                               
    05C7  jb L_05CA                                   
    05C9  ret                                         
L_05CA:
    05CA  cmp cx, 0xc8                                
    05CE  ret                                         

;----------------------------------------------------------------------------
sub_05CF:
    05CF  push cx                                     
    05D0  and cl, 0xfe                                
    05D3  mov al, 0x28                                
    05D5  mul cl                                      
    05D7  pop cx                                      
    05D8  test cl, 1                                  
    05DB  je L_05E0                                   
    05DD  add ax, 0x2000                              
L_05E0:
    05E0  push bx                                     
    05E1  shr bx, 1                                   
    05E3  shr bx, 1                                   
    05E5  add ax, bx                                  
    05E7  mov di, ax                                  
    05E9  pop bx                                      
    05EA  ret                                         

;----------------------------------------------------------------------------
sub_05EB:
    05EB  push bx                                     
    05EC  push cx                                     
    05ED  and bl, 3                                   
    05F0  xor bl, 3                                   
    05F3  shl bl, 1                                   
    05F5  mov cl, bl                                  
    05F7  mov dl, byte ptr [0x3b6]                    
    05FB  shl dl, cl                                  
    05FD  mov dh, 3                                   
    05FF  shl dh, cl                                  
    0601  cmp byte ptr [0x3b4], 0                     
    0606  jne L_061C                                  
    0608  push ds                                     
    0609  mov ax, 0xb800                              
    060C  mov ds, ax                                  
    060E  mov al, byte ptr [di]                       
    0610  not dh                                      
    0612  and al, dh                                  
    0614  or al, dl                                   
    0616  mov byte ptr [di], al                       
    0618  pop ds                                      
    0619  pop cx                                      
    061A  pop bx                                      
    061B  ret                                         
L_061C:
    061C  push ds                                     
    061D  mov ax, 0xb800                              
    0620  mov ds, ax                                  
    0622  xor byte ptr [di], dl                       
    0624  pop ds                                      
    0625  pop cx                                      
    0626  pop bx                                      
    0627  ret                                         

;----------------------------------------------------------------------------
sub_0628:
    0628  push bp                                     
    0629  mov bp, sp                                  
    062B  mov ax, word ptr [bp + 4]                   
    062E  mov word ptr [0x3b7], ax                    
    0631  mov ax, word ptr [bp + 6]                   
    0634  mov word ptr [0x3b9], ax                    
    0637  mov ax, word ptr [bp + 8]                   
    063A  mov word ptr [0x3bb], ax                    
    063D  mov ax, word ptr [bp + 0xa]                 
    0640  mov word ptr [0x3bd], ax                    
    0643  mov ax, word ptr [bp + 0xc]                 
    0646  and al, 3                                   
    0648  mov byte ptr [0x3b6], al                    
    064B  mov byte ptr [0x3b4], 0                     
    0650  call sub_0682                               
    0653  pop bp                                      
    0654  ret                                         

;----------------------------------------------------------------------------
sub_0655:
    0655  push bp                                     
    0656  mov bp, sp                                  
    0658  mov ax, word ptr [bp + 4]                   
    065B  mov word ptr [0x3b7], ax                    
    065E  mov ax, word ptr [bp + 6]                   
    0661  mov word ptr [0x3b9], ax                    
    0664  mov ax, word ptr [bp + 8]                   
    0667  mov word ptr [0x3bb], ax                    
    066A  mov ax, word ptr [bp + 0xa]                 
    066D  mov word ptr [0x3bd], ax                    
    0670  mov ax, word ptr [bp + 0xc]                 
    0673  and al, 3                                   
    0675  mov byte ptr [0x3b6], al                    
    0678  mov byte ptr [0x3b4], 0xff                  
    067D  call sub_0682                               
    0680  pop bp                                      
    0681  ret                                         

;----------------------------------------------------------------------------
sub_0682:
    0682  mov ax, word ptr [0x3bb]                    
    0685  sub ax, word ptr [0x3b7]                    
    0689  mov word ptr [0x3bf], ax                    
    068C  mov ax, word ptr [0x3bd]                    
    068F  sub ax, word ptr [0x3b9]                    
    0693  mov word ptr [0x3c1], ax                    
    0696  mov word ptr [0x3c9], 0                     
    069C  mov word ptr [0x3cb], 1                     
    06A2  mov word ptr [0x3c5], 1                     
    06A8  mov word ptr [0x3c7], 0                     
    06AE  cmp word ptr [0x3bf], 0                     
    06B3  jge L_06BF                                  
    06B5  mov word ptr [0x3c5], 0xffff                
    06BB  neg word ptr [0x3bf]                        
L_06BF:
    06BF  cmp word ptr [0x3c1], 0                     
    06C4  jge L_06D0                                  
    06C6  mov word ptr [0x3cb], 0xffff                
    06CC  neg word ptr [0x3c1]                        
L_06D0:
    06D0  mov ax, word ptr [0x3c1]                    
    06D3  cmp word ptr [0x3bf], ax                    
    06D7  jge L_0701                                  
    06D9  push word ptr [0x3bf]                       
    06DD  push word ptr [0x3c1]                       
    06E1  pop word ptr [0x3bf]                        
    06E5  pop word ptr [0x3c1]                        
    06E9  mov ax, word ptr [0x3c5]                    
    06EC  mov word ptr [0x3c9], ax                    
    06EF  mov word ptr [0x3c5], 0                     
    06F5  mov ax, word ptr [0x3cb]                    
    06F8  mov word ptr [0x3c7], ax                    
    06FB  mov word ptr [0x3cb], 0                     
L_0701:
    0701  mov ax, word ptr [0x3bf]                    
    0704  shr ax, 1                                   
    0706  mov word ptr [0x3c3], ax                    
    0709  mov word ptr [0x3cd], 1                     
    070F  mov bx, word ptr [0x3b7]                    
    0713  mov cx, word ptr [0x3b9]                    
    0717  call sub_05B0                               
L_071A:
    071A  mov ax, word ptr [0x3bf]                    
    071D  cmp word ptr [0x3cd], ax                    
    0721  jle L_0724                                  
    0723  ret                                         
L_0724:
    0724  add bx, word ptr [0x3c5]                    
    0728  add cx, word ptr [0x3c7]                    
    072C  mov ax, word ptr [0x3c1]                    
    072F  add word ptr [0x3c3], ax                    
    0733  inc word ptr [0x3cd]                        
    0737  mov ax, word ptr [0x3bf]                    
    073A  cmp word ptr [0x3c3], ax                    
    073E  jle L_074F                                  
    0740  mov ax, word ptr [0x3bf]                    
    0743  sub word ptr [0x3c3], ax                    
    0747  add bx, word ptr [0x3c9]                    
    074B  add cx, word ptr [0x3cb]                    
L_074F:
    074F  call sub_05B0                               
    0752  jmp L_071A                                  

;----------------------------------------------------------------------------
sub_0754:
    0754  push bp                                     
    0755  mov bp, sp                                  
    0757  mov bx, word ptr [bp + 4]                   
    075A  and bx, 0xf                                 
    075E  shl bx, 1                                   
    0760  mov ax, word ptr [bp + 6]                   
    0763  mov word ptr [bx + 0x55f], ax               
    0767  mov word ptr [bx + 0x433], ax               
    076B  mov ax, word ptr [bp + 8]                   
    076E  mov word ptr [bx + 0x57f], ax               
    0772  mov word ptr [bx + 0x455], ax               
    0776  mov ax, word ptr [bp + 0xa]                 
    0779  mov word ptr [bx + 0x477], ax               
    077D  mov ax, word ptr [bp + 0xc]                 
    0780  mov word ptr [bx + 0x5a3], ax               
    0784  mov word ptr [bx + 0x4db], ax               
    0788  mov ax, word ptr [bp + 0xe]                 
    078B  mov word ptr [bx + 0x5c3], ax               
    078F  mov word ptr [bx + 0x4fd], ax               
    0793  mov ax, word ptr [bp + 0x10]                
    0796  mov word ptr [bx + 0x5e3], ax               
    079A  mov word ptr [bx + 0x51f], ax               
    079E  mov ax, word ptr [bp + 0x12]                
    07A1  mov word ptr [bx + 0x603], ax               
    07A5  mov word ptr [bx + 0x53f], ax               
    07A9  mov word ptr [bx + 0x413], 0                
    07AF  pop bp                                      
    07B0  ret                                         

;----------------------------------------------------------------------------
sub_07B1:
    07B1  push bp                                     
    07B2  mov bp, sp                                  
    07B4  mov bx, word ptr [bp + 4]                   
    07B7  and bx, 0xf                                 
    07BB  shl bx, 1                                   
    07BD  mov ax, word ptr [bp + 6]                   
    07C0  and ax, 0xfffc                              
    07C3  mov word ptr [bx + 0x497], ax               
    07C7  mov ax, word ptr [bp + 8]                   
    07CA  mov word ptr [bx + 0x4b9], ax               
    07CE  call sub_0935                               
    07D1  pop bp                                      
    07D2  ret                                         

;----------------------------------------------------------------------------
sub_07D3:
    07D3  push bp                                     
    07D4  mov bp, sp                                  
    07D6  mov bx, word ptr [bp + 4]                   
    07D9  and bx, 0xf                                 
    07DD  shl bx, 1                                   
    07DF  call sub_0984                               
    07E2  pop bp                                      
    07E3  ret                                         

;----------------------------------------------------------------------------
sub_07E4:
    07E4  push bp                                     
    07E5  mov bp, sp                                  
    07E7  mov bx, word ptr [bp + 4]                   
    07EA  and bx, 0xf                                 
    07EE  shl bx, 1                                   
    07F0  mov ax, word ptr [bp + 6]                   
    07F3  and ax, 0xfffc                              
    07F6  mov word ptr [0x59f], ax                    
    07F9  mov ax, word ptr [bp + 8]                   
    07FC  mov word ptr [0x5a1], ax                    
    07FF  call sub_0997                               
    0802  pop bp                                      
    0803  ret                                         

;----------------------------------------------------------------------------
sub_0804:
    0804  push bp                                     
    0805  mov bp, sp                                  
    0807  mov bx, word ptr [bp + 4]                   
    080A  and bx, 0xf                                 
    080E  shl bx, 1                                   
    0810  mov ax, word ptr [bp + 6]                   
    0813  mov word ptr [bx + 0x55f], ax               
    0817  mov ax, word ptr [bp + 8]                   
    081A  mov word ptr [bx + 0x57f], ax               
    081E  mov ax, word ptr [bp + 0xa]                 
    0821  mov word ptr [bx + 0x5a3], ax               
    0825  mov ax, word ptr [bp + 0xc]                 
    0828  mov word ptr [bx + 0x5c3], ax               
    082C  mov ax, word ptr [bp + 0xe]                 
    082F  mov word ptr [bx + 0x5e3], ax               
    0833  mov ax, word ptr [bp + 0x10]                
    0836  mov word ptr [bx + 0x603], ax               
    083A  pop bp                                      
    083B  ret                                         

;----------------------------------------------------------------------------
sub_083C:
    083C  push bp                                     
    083D  mov bp, sp                                  
    083F  mov ax, word ptr [bp + 4]                   
    0842  cmp ax, 0                                   
    0845  jne L_084A                                  
    0847  mov ax, 0x627                               
L_084A:
    084A  mov word ptr [0x625], ax                    
    084D  pop bp                                      
    084E  ret                                         

;----------------------------------------------------------------------------
sub_084F:
    084F  push bp                                     
    0850  mov bp, sp                                  
    0852  mov bx, 0x20                                
    0855  mov ax, word ptr [bp + 4]                   
    0858  mov word ptr [bx + 0x497], ax               
    085C  mov ax, word ptr [bp + 6]                   
    085F  mov word ptr [bx + 0x4b9], ax               
    0863  mov ax, word ptr [bp + 8]                   
    0866  mov word ptr [bx + 0x4db], ax               
    086A  mov ax, word ptr [bp + 0xa]                 
    086D  mov word ptr [bx + 0x4fd], ax               
    0871  call sub_0A32                               
    0874  pop bp                                      
    0875  ret                                         

;----------------------------------------------------------------------------
sub_0876:
    0876  push bp                                     
    0877  mov bp, sp                                  
    0879  call sub_0CBA                               
    087C  call sub_0D13                               
    087F  pop bp                                      
    0880  ret                                         

;----------------------------------------------------------------------------
sub_0881:
    0881  push bp                                     
    0882  mov bp, sp                                  
    0884  mov bx, 0x20                                
    0887  mov ax, word ptr [bp + 4]                   
    088A  mov word ptr [bx + 0x497], ax               
    088E  mov ax, word ptr [bp + 6]                   
    0891  mov word ptr [bx + 0x4b9], ax               
    0895  mov ax, word ptr [bp + 8]                   
    0898  shr ax, 1                                   
    089A  shr ax, 1                                   
    089C  inc ax                                      
    089D  mov word ptr [bx + 0x4db], ax               
    08A1  mov ax, word ptr [bp + 0xa]                 
    08A4  mov word ptr [bx + 0x4fd], ax               
    08A8  call sub_0A3C                               
    08AB  pop bp                                      
    08AC  ret                                         

;----------------------------------------------------------------------------
sub_08AD:
    08AD  push bp                                     
    08AE  mov bp, sp                                  
    08B0  mov bx, 0x20                                
    08B3  mov ax, word ptr [bp + 4]                   
    08B6  and ax, 0xfffc                              
    08B9  mov word ptr [bx + 0x497], ax               
    08BD  mov ax, word ptr [bp + 6]                   
    08C0  mov word ptr [bx + 0x4b9], ax               
    08C4  mov ax, word ptr [bp + 8]                   
    08C7  mov word ptr [bx + 0x433], ax               
    08CB  mov ax, word ptr [bp + 0xa]                 
    08CE  mov word ptr [bx + 0x455], ax               
    08D2  mov ax, word ptr [bp + 0xc]                 
    08D5  mov word ptr [bx + 0x4db], ax               
    08D9  mov ax, word ptr [bp + 0xe]                 
    08DC  mov word ptr [bx + 0x4fd], ax               
    08E0  call sub_0CF3                               
    08E3  pop bp                                      
    08E4  ret                                         

;----------------------------------------------------------------------------
sub_08E5:
    08E5  push bp                                     
    08E6  mov bp, sp                                  
    08E8  mov bx, 0x20                                
    08EB  mov ax, word ptr [bp + 4]                   
    08EE  and ax, 0xfffc                              
    08F1  mov word ptr [bx + 0x497], ax               
    08F5  mov ax, word ptr [bp + 6]                   
    08F8  mov word ptr [bx + 0x4b9], ax               
    08FC  mov ah, 0                                   
    08FE  mov si, word ptr [bp + 8]                   
    0901  mov al, byte ptr [si]                       
    0903  mov word ptr [bx + 0x4db], ax               
    0907  mov al, byte ptr [si + 1]                   
    090A  mov word ptr [bx + 0x4fd], ax               
    090E  add si, 2                                   
    0911  mov word ptr [bx + 0x433], si               
    0915  mov dl, byte ptr [bp + 0xa]                 
    0918  and dl, 3                                   
    091B  mov al, 0                                   
    091D  mov cl, 2                                   
    091F  or al, dl                                   
    0921  shl dl, cl                                  
    0923  or al, dl                                   
    0925  shl dl, cl                                  
    0927  or al, dl                                   
    0929  shl dl, cl                                  
    092B  or al, dl                                   
    092D  mov byte ptr [0x623], al                    
    0930  call sub_0C1E                               
    0933  pop bp                                      
    0934  ret                                         

;----------------------------------------------------------------------------
sub_0935:
    0935  mov ax, word ptr [bx + 0x55f]               
    0939  mov word ptr [bx + 0x433], ax               
    093D  mov ax, word ptr [bx + 0x57f]               
    0941  mov word ptr [bx + 0x455], ax               
    0945  mov ax, word ptr [bx + 0x5a3]               
    0949  mov word ptr [bx + 0x4db], ax               
    094D  mov ax, word ptr [bx + 0x5c3]               
    0951  mov word ptr [bx + 0x4fd], ax               
    0955  mov ax, word ptr [bx + 0x5e3]               
    0959  mov word ptr [bx + 0x51f], ax               
    095D  mov ax, word ptr [bx + 0x603]               
    0961  mov word ptr [bx + 0x53f], ax               
    0965  call sub_0A65                               
    0968  call sub_0A90                               
    096B  call sub_0D30                               
    096E  call sub_0CD2                               
    0971  mov word ptr [bx + 0x413], 0xffff           
    0977  mov word ptr [bx + 0x3cf], 0xffff           
    097D  call sub_0D13                               
    0980  call sub_0D48                               
    0983  ret                                         

;----------------------------------------------------------------------------
sub_0984:
    0984  call sub_0BFF                               
    0987  mov word ptr [bx + 0x413], 0                
    098D  call sub_0A65                               
    0990  call sub_0A90                               
    0993  call sub_0D13                               
    0996  ret                                         

;----------------------------------------------------------------------------
sub_0997:
    0997  call sub_0A65                               
    099A  call sub_0A90                               
    099D  push word ptr [bx + 0x497]                  
    09A1  push word ptr [bx + 0x4b9]                  
    09A5  push word ptr [bx + 0x4db]                  
    09A9  push word ptr [bx + 0x4fd]                  
    09AD  mov ax, word ptr [0x59f]                    
    09B0  mov word ptr [bx + 0x497], ax               
    09B4  mov ax, word ptr [0x5a1]                    
    09B7  mov word ptr [bx + 0x4b9], ax               
    09BB  mov ax, word ptr [bx + 0x5a3]               
    09BF  mov word ptr [bx + 0x4db], ax               
    09C3  mov ax, word ptr [bx + 0x5c3]               
    09C7  mov word ptr [bx + 0x4fd], ax               
    09CB  call sub_0A7C                               
    09CE  call sub_0A90                               
    09D1  pop word ptr [bx + 0x4fd]                   
    09D5  pop word ptr [bx + 0x4db]                   
    09D9  pop word ptr [bx + 0x4b9]                   
    09DD  pop word ptr [bx + 0x497]                   
    09E1  mov word ptr [bx + 0x3cf], 0xffff           
    09E7  call sub_0D30                               
    09EA  mov ax, word ptr [0x59f]                    
    09ED  mov word ptr [bx + 0x497], ax               
    09F1  mov ax, word ptr [0x5a1]                    
    09F4  mov word ptr [bx + 0x4b9], ax               
    09F8  mov ax, word ptr [bx + 0x55f]               
    09FC  mov word ptr [bx + 0x433], ax               
    0A00  mov ax, word ptr [bx + 0x57f]               
    0A04  mov word ptr [bx + 0x455], ax               
    0A08  mov ax, word ptr [bx + 0x5a3]               
    0A0C  mov word ptr [bx + 0x4db], ax               
    0A10  mov ax, word ptr [bx + 0x5c3]               
    0A14  mov word ptr [bx + 0x4fd], ax               
    0A18  mov ax, word ptr [bx + 0x5e3]               
    0A1C  mov word ptr [bx + 0x51f], ax               
    0A20  mov ax, word ptr [bx + 0x603]               
    0A24  mov word ptr [bx + 0x53f], ax               
    0A28  call sub_0CD2                               
    0A2B  call sub_0D13                               
    0A2E  call sub_0D48                               
    0A31  ret                                         

;----------------------------------------------------------------------------
sub_0A32:
    0A32  call sub_0A65                               
    0A35  call sub_0A90                               
    0A38  call sub_0D30                               
    0A3B  ret                                         

;----------------------------------------------------------------------------
sub_0A3C:
    0A3C  call sub_0A65                               
    0A3F  call sub_0A90                               
    0A42  mov bx, 0                                   
    0A45  mov dx, 0                                   
    0A48  mov ax, 0                                   
L_0A4B:
    0A4B  cmp word ptr [bx + 0x3cf], -1               
    0A50  jne L_0A5B                                  
    0A52  mov di, 1                                   
    0A55  mov cl, dl                                  
    0A57  shl di, cl                                  
    0A59  or ax, di                                   
L_0A5B:
    0A5B  add bx, 2                                   
    0A5E  inc dx                                      
    0A5F  cmp dx, 0x10                                
    0A62  jne L_0A4B                                  
    0A64  ret                                         

;----------------------------------------------------------------------------
sub_0A65:
    0A65  call sub_0A7C                               
    0A68  push bx                                     
    0A69  mov cx, 0x11                                
    0A6C  mov bx, 0                                   
    0A6F  mov word ptr [bx + 0x3cf], 0                
    0A75  add bx, 2                                   
    0A78  loop 0xa6f                                  
    0A7A  pop bx                                      
    0A7B  ret                                         

;----------------------------------------------------------------------------
sub_0A7C:
    0A7C  push bx                                     
    0A7D  mov cx, 0x11                                
    0A80  mov bx, 0                                   
    0A83  mov word ptr [bx + 0x3f1], 0                
    0A89  add bx, 2                                   
    0A8C  loop 0xa83                                  
    0A8E  pop bx                                      
    0A8F  ret                                         

;----------------------------------------------------------------------------
sub_0A90:
    0A90  push bx                                     
    0A91  push si                                     
    0A92  cmp word ptr [bx + 0x3f1], -1               
    0A97  je L_0B02                                   
    0A99  mov word ptr [bx + 0x3f1], 0xffff           
    0A9F  mov si, bx                                  
    0AA1  mov bx, 0                                   
L_0AA4:
    0AA4  cmp word ptr [bx + 0x413], -1               
    0AA9  jne L_0AFA                                  
    0AAB  cmp si, bx                                  
    0AAD  je L_0AFA                                   
    0AAF  call sub_0B05                               
    0AB2  jae L_0ABD                                  
    0AB4  mov word ptr [bx + 0x3cf], 0xffff           
    0ABA  call sub_0A90                               
L_0ABD:
    0ABD  add word ptr [bx + 0x497], 0x140            
    0AC3  sub word ptr [bx + 0x4b9], 2                
    0AC8  call sub_0B05                               
    0ACB  jae L_0AD6                                  
    0ACD  mov word ptr [bx + 0x3cf], 0xffff           
    0AD3  call sub_0A90                               
L_0AD6:
    0AD6  sub word ptr [bx + 0x497], 0x280            
    0ADC  add word ptr [bx + 0x4b9], 4                
    0AE1  call sub_0B05                               
    0AE4  jae L_0AEF                                  
    0AE6  mov word ptr [bx + 0x3cf], 0xffff           
    0AEC  call sub_0A90                               
L_0AEF:
    0AEF  add word ptr [bx + 0x497], 0x140            
    0AF5  sub word ptr [bx + 0x4b9], 2                
L_0AFA:
    0AFA  add bx, 2                                   
    0AFD  cmp bx, 0x20                                
    0B00  jne L_0AA4                                  
L_0B02:
    0B02  pop si                                      
    0B03  pop bx                                      
    0B04  ret                                         

;----------------------------------------------------------------------------
sub_0B05:
    0B05  mov ax, word ptr [bx + 0x497]               
    0B09  cmp ax, word ptr [si + 0x497]               
    0B0D  jl L_0B25                                   
    0B0F  mov ax, word ptr [si + 0x4db]               
    0B13  shl ax, 1                                   
    0B15  shl ax, 1                                   
    0B17  add ax, word ptr [si + 0x497]               
    0B1B  dec ax                                      
    0B1C  cmp word ptr [bx + 0x497], ax               
    0B20  jle L_0B3B                                  
    0B22  jmp L_0B69                                  
    0B24  db 90
L_0B25:
    0B25  mov ax, word ptr [bx + 0x4db]               
    0B29  shl ax, 1                                   
    0B2B  shl ax, 1                                   
    0B2D  add ax, word ptr [bx + 0x497]               
    0B31  dec ax                                      
    0B32  cmp ax, word ptr [si + 0x497]               
    0B36  jge L_0B3B                                  
    0B38  jmp L_0B69                                  
    0B3A  db 90
L_0B3B:
    0B3B  mov ax, word ptr [bx + 0x4b9]               
    0B3F  cmp ax, word ptr [si + 0x4b9]               
    0B43  jl L_0B57                                   
    0B45  mov ax, word ptr [si + 0x4fd]               
    0B49  add ax, word ptr [si + 0x4b9]               
    0B4D  dec ax                                      
    0B4E  cmp word ptr [bx + 0x4b9], ax               
    0B52  jle L_0B6C                                  
    0B54  jmp L_0B69                                  
    0B56  db 90
L_0B57:
    0B57  mov ax, word ptr [bx + 0x4fd]               
    0B5B  add ax, word ptr [bx + 0x4b9]               
    0B5F  dec ax                                      
    0B60  cmp ax, word ptr [si + 0x4b9]               
    0B64  jge L_0B6C                                  
    0B66  jmp L_0B69                                  
    0B68  db 90
L_0B69:
    0B69  or al, al                                   
    0B6B  ret                                         
L_0B6C:
    0B6C  stc                                         
    0B6D  ret                                         

;----------------------------------------------------------------------------
sub_0B6E:
    0B6E  mov ax, word ptr [bx + 0x497]               
    0B72  cmp ax, word ptr [si + 0x497]               
    0B76  jl L_0B98                                   
    0B78  mov ax, word ptr [si + 0x4db]               
    0B7C  shl ax, 1                                   
    0B7E  shl ax, 1                                   
    0B80  add ax, word ptr [si + 0x497]               
    0B84  sub ax, word ptr [si + 0x51f]               
    0B88  dec ax                                      
    0B89  mov cx, word ptr [bx + 0x497]               
    0B8D  add cx, word ptr [bx + 0x51f]               
    0B91  cmp cx, ax                                  
    0B93  jle L_0BB8                                  
    0B95  jmp L_0BFA                                  
    0B97  db 90
L_0B98:
    0B98  mov ax, word ptr [bx + 0x4db]               
    0B9C  shl ax, 1                                   
    0B9E  shl ax, 1                                   
    0BA0  add ax, word ptr [bx + 0x497]               
    0BA4  sub ax, word ptr [bx + 0x51f]               
    0BA8  dec ax                                      
    0BA9  mov cx, word ptr [si + 0x497]               
    0BAD  add cx, word ptr [si + 0x51f]               
    0BB1  cmp ax, cx                                  
    0BB3  jge L_0BB8                                  
    0BB5  jmp L_0BFA                                  
    0BB7  db 90
L_0BB8:
    0BB8  mov ax, word ptr [bx + 0x4b9]               
    0BBC  cmp ax, word ptr [si + 0x4b9]               
    0BC0  jl L_0BDE                                   
    0BC2  mov ax, word ptr [si + 0x4fd]               
    0BC6  add ax, word ptr [si + 0x4b9]               
    0BCA  sub ax, word ptr [si + 0x53f]               
    0BCE  dec ax                                      
    0BCF  mov cx, word ptr [bx + 0x4b9]               
    0BD3  add cx, word ptr [bx + 0x53f]               
    0BD7  cmp cx, ax                                  
    0BD9  jle L_0BFD                                  
    0BDB  jmp L_0BFA                                  
    0BDD  db 90
L_0BDE:
    0BDE  mov ax, word ptr [bx + 0x4fd]               
    0BE2  add ax, word ptr [bx + 0x4b9]               
    0BE6  sub ax, word ptr [bx + 0x53f]               
    0BEA  dec ax                                      
    0BEB  mov cx, word ptr [si + 0x4b9]               
    0BEF  add cx, word ptr [si + 0x53f]               
    0BF3  cmp ax, cx                                  
    0BF5  jge L_0BFD                                  
    0BF7  jmp L_0BFA                                  
    0BF9  db 90
L_0BFA:
    0BFA  or al, al                                   
    0BFC  ret                                         
L_0BFD:
    0BFD  stc                                         
    0BFE  ret                                         

;----------------------------------------------------------------------------
sub_0BFF:
    0BFF  push es                                     
    0C00  push si                                     
    0C01  push cx                                     
    0C02  call sub_0C3D                               
    0C05  mov si, word ptr [bx + 0x477]               
    0C09  mov cx, word ptr [bx + 0x4fd]               
    0C0D  mov ax, 0xb800                              
    0C10  mov es, ax                                  
    0C12  call sub_0C62                               
    0C15  call sub_0C9E                               
    0C18  loop 0xc12                                  
    0C1A  pop cx                                      
    0C1B  pop si                                      
    0C1C  pop es                                      
    0C1D  ret                                         

;----------------------------------------------------------------------------
sub_0C1E:
    0C1E  push es                                     
    0C1F  push si                                     
    0C20  push cx                                     
    0C21  call sub_0C3D                               
    0C24  mov si, word ptr [bx + 0x433]               
    0C28  mov cx, word ptr [bx + 0x4fd]               
    0C2C  mov ax, 0xb800                              
    0C2F  mov es, ax                                  
    0C31  call sub_0C8A                               
    0C34  call sub_0C9E                               
    0C37  loop 0xc31                                  
    0C39  pop cx                                      
    0C3A  pop si                                      
    0C3B  pop es                                      
    0C3C  ret                                         

;----------------------------------------------------------------------------
sub_0C3D:
    0C3D  push bx                                     
    0C3E  push cx                                     
    0C3F  mov cx, word ptr [bx + 0x4b9]               
    0C43  mov ax, word ptr [bx + 0x497]               
    0C47  mov bx, ax                                  
    0C49  call sub_05CF                               
    0C4C  test cx, 1                                  
    0C50  je L_0C5A                                   
    0C52  mov byte ptr [0x624], 0                     
    0C57  pop cx                                      
    0C58  pop bx                                      
    0C59  ret                                         
L_0C5A:
    0C5A  mov byte ptr [0x624], 0xff                  
    0C5F  pop cx                                      
    0C60  pop bx                                      
    0C61  ret                                         

;----------------------------------------------------------------------------
sub_0C62:
    0C62  push cx                                     
    0C63  cld                                         
    0C64  mov cx, word ptr ss:[bx + 0x4db]            
    0C69  rep movsb byte ptr es:[di], byte ptr [si]   
    0C6B  pop cx                                      
    0C6C  ret                                         

;----------------------------------------------------------------------------
sub_0C6D:
    0C6D  push cx                                     
    0C6E  mov cx, word ptr [bx + 0x4db]               
    0C72  mov bp, word ptr [bx + 0x455]               
    0C76  mov al, byte ptr [bp + si]                  
    0C78  and al, byte ptr es:[di]                    
    0C7B  mov bp, word ptr [bx + 0x433]               
    0C7F  or al, byte ptr [bp + si]                   
    0C81  mov byte ptr es:[di], al                    
    0C84  inc si                                      
    0C85  inc di                                      
    0C86  loop 0xc72                                  
    0C88  pop cx                                      
    0C89  ret                                         

;----------------------------------------------------------------------------
sub_0C8A:
    0C8A  push cx                                     
    0C8B  mov cx, word ptr [bx + 0x4db]               
    0C8F  mov al, byte ptr [si]                       
    0C91  and al, byte ptr [0x623]                    
    0C95  mov byte ptr es:[di], al                    
    0C98  inc si                                      
    0C99  inc di                                      
    0C9A  loop 0xc8f                                  
    0C9C  pop cx                                      
    0C9D  ret                                         

;----------------------------------------------------------------------------
sub_0C9E:
    0C9E  sub di, word ptr ss:[bx + 0x4db]            
    0CA3  not byte ptr ss:[0x624]                     
    0CA8  cmp byte ptr ss:[0x624], 0xff               
    0CAE  je L_0CB5                                   
    0CB0  add di, 0x2000                              
    0CB4  ret                                         
L_0CB5:
    0CB5  sub di, 0x1fb0                              
    0CB9  ret                                         

;----------------------------------------------------------------------------
sub_0CBA:
    0CBA  push bx                                     
    0CBB  mov bx, 0                                   
L_0CBE:
    0CBE  cmp word ptr [bx + 0x3cf], -1               
    0CC3  jne L_0CC8                                  
    0CC5  call sub_0CD2                               
L_0CC8:
    0CC8  add bx, 2                                   
    0CCB  cmp bx, 0x20                                
    0CCE  jne L_0CBE                                  
    0CD0  pop bx                                      
    0CD1  ret                                         

;----------------------------------------------------------------------------
sub_0CD2:
    0CD2  call sub_0C3D                               
    0CD5  mov si, di                                  
    0CD7  mov di, word ptr [bx + 0x477]               
    0CDB  mov cx, word ptr [bx + 0x4fd]               
    0CDF  push ds                                     
    0CE0  mov ax, 0xb800                              
    0CE3  mov ds, ax                                  
    0CE5  call sub_0C62                               
    0CE8  xchg di, si                                 
    0CEA  call sub_0C9E                               
    0CED  xchg di, si                                 
    0CEF  loop 0xce5                                  
    0CF1  pop ds                                      
    0CF2  ret                                         

;----------------------------------------------------------------------------
sub_0CF3:
    0CF3  push es                                     
    0CF4  push bx                                     
    0CF5  push cx                                     
    0CF6  push si                                     
    0CF7  call sub_0C3D                               
    0CFA  mov si, 0                                   
    0CFD  mov cx, word ptr [bx + 0x4fd]               
    0D01  mov ax, 0xb800                              
    0D04  mov es, ax                                  
    0D06  call sub_0C6D                               
    0D09  call sub_0C9E                               
    0D0C  loop 0xd06                                  
    0D0E  pop si                                      
    0D0F  pop cx                                      
    0D10  pop bx                                      
    0D11  pop es                                      
    0D12  ret                                         

;----------------------------------------------------------------------------
sub_0D13:
    0D13  push bx                                     
    0D14  mov cx, 0x10                                
    0D17  mov si, word ptr [0x625]                    
    0D1B  mov bx, word ptr [si]                       
    0D1D  shl bx, 1                                   
    0D1F  cmp word ptr [bx + 0x3cf], -1               
    0D24  jne L_0D29                                  
    0D26  call sub_0CF3                               
L_0D29:
    0D29  add si, 2                                   
    0D2C  loop 0xd1b                                  
    0D2E  pop bx                                      
    0D2F  ret                                         

;----------------------------------------------------------------------------
sub_0D30:
    0D30  push bx                                     
    0D31  mov cx, 0x10                                
    0D34  mov bx, 0                                   
    0D37  cmp word ptr [bx + 0x3cf], -1               
    0D3C  jne L_0D41                                  
    0D3E  call sub_0BFF                               
L_0D41:
    0D41  add bx, 2                                   
    0D44  loop 0xd37                                  
    0D46  pop bx                                      
    0D47  ret                                         

;----------------------------------------------------------------------------
sub_0D48:
    0D48  mov si, bx                                  
    0D4A  mov dx, 0                                   
    0D4D  mov bx, 0                                   
    0D50  mov ax, 0                                   
L_0D53:
    0D53  cmp word ptr [bx + 0x413], -1               
    0D58  jne L_0DAF                                  
    0D5A  cmp si, bx                                  
    0D5C  je L_0DAF                                   
    0D5E  push ax                                     
    0D5F  call sub_0B6E                               
    0D62  pop ax                                      
    0D63  jae L_0D6E                                  
    0D65  mov di, 1                                   
    0D68  mov cl, dl                                  
    0D6A  shl di, cl                                  
    0D6C  or ax, di                                   
L_0D6E:
    0D6E  add word ptr [bx + 0x497], 0x140            
    0D74  sub word ptr [bx + 0x4b9], 2                
    0D79  push ax                                     
    0D7A  call sub_0B6E                               
    0D7D  pop ax                                      
    0D7E  jae L_0D89                                  
    0D80  mov di, 1                                   
    0D83  mov cl, dl                                  
    0D85  shl di, cl                                  
    0D87  or ax, di                                   
L_0D89:
    0D89  sub word ptr [bx + 0x497], 0x280            
    0D8F  add word ptr [bx + 0x4b9], 4                
    0D94  push ax                                     
    0D95  call sub_0B6E                               
    0D98  pop ax                                      
    0D99  jae L_0DA4                                  
    0D9B  mov di, 1                                   
    0D9E  mov cl, dl                                  
    0DA0  shl di, cl                                  
    0DA2  or ax, di                                   
L_0DA4:
    0DA4  add word ptr [bx + 0x497], 0x140            
    0DAA  sub word ptr [bx + 0x4b9], 2                
L_0DAF:
    0DAF  add bx, 2                                   
    0DB2  inc dx                                      
    0DB3  cmp dx, 0x10                                
    0DB6  jne L_0D53                                  
    0DB8  ret                                         
    0DB9  db 00, 00

;----------------------------------------------------------------------------
sub_0DBB:
    0DBB  push bp                                     
    0DBC  mov bp, sp                                  
    0DBE  mov dx, 0x201                               
    0DC1  mov word ptr [0x66f], 0                     
    0DC7  mov word ptr [0x671], 0                     
    0DCD  in al, dx                                   
    0DCE  test al, 0x10                               
    0DD0  jne L_0DD8                                  
    0DD2  mov word ptr [0x66f], 0xffff                
L_0DD8:
    0DD8  test al, 0x20                               
    0DDA  jne L_0DE2                                  
    0DDC  mov word ptr [0x671], 0xffff                
L_0DE2:
    0DE2  mov bx, 0                                   
    0DE5  mov cx, 0                                   
    0DE8  mov ah, 0                                   
    0DEA  out dx, al                                  
L_0DEB:
    0DEB  in al, dx                                   
    0DEC  rcr al, 1                                   
    0DEE  adc bl, ah                                  
    0DF0  rcr al, 1                                   
    0DF2  adc cl, ah                                  
    0DF4  rcr al, 1                                   
    0DF6  inc ch                                      
    0DF8  jne L_0DEB                                  
    0DFA  mov ch, 0                                   
    0DFC  mov word ptr [0x66b], bx                    
    0E00  mov word ptr [0x66d], cx                    
    0E04  pop bp                                      
    0E05  ret                                         

;----------------------------------------------------------------------------
sub_0E06:
    0E06  mov ax, ds                                  
    0E08  mov word ptr cs:[0xdb9], ax                 
    0E0C  push ds                                     
    0E0D  mov ax, 0                                   
    0E10  mov ds, ax                                  
    0E12  mov di, 0x24                                
    0E15  mov ax, word ptr [di]                       
    0E17  mov bx, word ptr [di + 2]                   
    0E1A  mov cx, 0xe48                               
    0E1D  mov dx, cs                                  
    0E1F  cli                                         
    0E20  mov word ptr [di], cx                       
    0E22  mov word ptr [di + 2], dx                   
    0E25  sti                                         
    0E26  pop ds                                      
    0E27  mov word ptr [0x647], ax                    
    0E2A  mov word ptr [0x649], bx                    
    0E2E  ret                                         

;----------------------------------------------------------------------------
sub_0E2F:
    0E2F  mov ax, word ptr [0x647]                    
    0E32  mov bx, word ptr [0x649]                    
    0E36  mov di, 0x24                                
    0E39  push ds                                     
    0E3A  mov cx, 0                                   
    0E3D  mov ds, cx                                  
    0E3F  cli                                         
    0E40  mov word ptr [di], ax                       
    0E42  mov word ptr [di + 2], bx                   
    0E45  sti                                         
    0E46  pop ds                                      
    0E47  ret                                         

;----------------------------------------------------------------------------
sub_0E48:
    0E48  sti                                         
    0E49  push ax                                     
    0E4A  push cx                                     
    0E4B  push si                                     
    0E4C  push ds                                     
    0E4D  cld                                         
    0E4E  mov ax, word ptr cs:[0xdb9]                 
    0E52  mov ds, ax                                  
    0E54  in al, 0x60                                 
    0E56  push ax                                     
    0E57  in al, 0x61                                 
    0E59  mov ah, al                                  
    0E5B  or al, 0x80                                 
    0E5D  out 0x61, al                                
    0E5F  xchg al, ah                                 
    0E61  out 0x61, al                                
    0E63  pop ax                                      
    0E64  mov byte ptr [0x658], al                    
    0E67  call sub_0E74                               
    0E6A  cli                                         
    0E6B  mov al, 0x20                                
    0E6D  out 0x20, al                                
    0E6F  pop ds                                      
    0E70  pop si                                      
    0E71  pop cx                                      
    0E72  pop ax                                      
    0E73  iret                                        

;----------------------------------------------------------------------------
sub_0E74:
    0E74  mov si, 0x676                               
    0E77  mov al, byte ptr [0x658]                    
    0E7A  int 0x65                                    
    0E7C  nop                                         
    0E7D  cmp al, byte ptr [si]                       
    0E7F  je L_0E87                                   
    0E81  add si, 3                                   
    0E84  loop 0xe7d                                  
    0E86  ret                                         
L_0E87:
    0E87  inc si                                      
    0E88  jmp word ptr [si]                           

;----------------------------------------------------------------------------
sub_0E8A:
    0E8A  mov byte ptr [0x64b], 0xff                  
    0E8F  mov word ptr [0x659], 4                     
    0E95  mov word ptr [0x65b], 4                     
    0E9B  mov word ptr [0x65d], 1                     
    0EA1  mov word ptr [0x65f], 1                     
    0EA7  call sub_1128                               
    0EAA  ret                                         

;----------------------------------------------------------------------------
sub_0EAB:
    0EAB  mov byte ptr [0x64b], 0                     
    0EB0  cmp word ptr [0x659], 4                     
    0EB5  jne L_0EBA                                  
    0EB7  call sub_1061                               
L_0EBA:
    0EBA  cmp word ptr [0x65d], 1                     
    0EBF  je L_0EC2                                   
    0EC1  ret                                         
L_0EC2:
    0EC2  cmp byte ptr [0x64c], 0xff                  
    0EC7  jne L_0ED0                                  
    0EC9  mov word ptr [0x65d], 2                     
    0ECF  ret                                         
L_0ED0:
    0ED0  mov word ptr [0x65d], 0                     
    0ED6  ret                                         

;----------------------------------------------------------------------------
sub_0ED7:
    0ED7  mov byte ptr [0x64c], 0xff                  
    0EDC  mov word ptr [0x659], 0                     
    0EE2  mov word ptr [0x65b], 0                     
    0EE8  mov word ptr [0x65d], 2                     
    0EEE  mov word ptr [0x65f], 2                     
    0EF4  call sub_1128                               
    0EF7  ret                                         

;----------------------------------------------------------------------------
sub_0EF8:
    0EF8  mov byte ptr [0x64c], 0                     
    0EFD  cmp word ptr [0x659], 0                     
    0F02  jne L_0F07                                  
    0F04  call sub_1061                               
L_0F07:
    0F07  cmp word ptr [0x65d], 2                     
    0F0C  je L_0F0F                                   
    0F0E  ret                                         
L_0F0F:
    0F0F  cmp byte ptr [0x64b], 0xff                  
    0F14  jne L_0F1D                                  
    0F16  mov word ptr [0x65d], 1                     
    0F1C  ret                                         
L_0F1D:
    0F1D  mov word ptr [0x65d], 0                     
    0F23  ret                                         

;----------------------------------------------------------------------------
sub_0F24:
    0F24  mov byte ptr [0x64d], 0xff                  
    0F29  mov word ptr [0x659], 2                     
    0F2F  mov word ptr [0x65b], 2                     
    0F35  ret                                         

;----------------------------------------------------------------------------
sub_0F36:
    0F36  mov byte ptr [0x64d], 0                     
    0F3B  cmp word ptr [0x659], 2                     
    0F40  jne L_0F45                                  
    0F42  call sub_1061                               
L_0F45:
    0F45  ret                                         

;----------------------------------------------------------------------------
sub_0F46:
    0F46  mov byte ptr [0x64e], 0xff                  
    0F4B  mov word ptr [0x659], 6                     
    0F51  mov word ptr [0x65b], 6                     
    0F57  ret                                         

;----------------------------------------------------------------------------
sub_0F58:
    0F58  mov byte ptr [0x64e], 0                     
    0F5D  cmp word ptr [0x659], 6                     
    0F62  jne L_0F67                                  
    0F64  call sub_1061                               
L_0F67:
    0F67  ret                                         
    0F68  db C6, 06, 4F, 06, FF, C7, 06, 59, 06, 01, 00, C7, 06, 5B, 06, 01
    0F78  db 00, C3, C6, 06, 4F, 06, 00, 83, 3E, 59, 06, 01, 75, 03, E8, D8
    0F88  db 00, C3, C6, 06, 50, 06, FF, C7, 06, 59, 06, 03, 00, C7, 06, 5B
    0F98  db 06, 03, 00, C3, C6, 06, 50, 06, 00, 83, 3E, 59, 06, 03, 75, 03
    0FA8  db E8, B6, 00, C3, C6, 06, 51, 06, FF, C7, 06, 59, 06, 07, 00, C7
    0FB8  db 06, 5B, 06, 07, 00, C3, C6, 06, 51, 06, 00, 83, 3E, 59, 06, 07
    0FC8  db 75, 03, E8, 94, 00, C3, C6, 06, 52, 06, FF, C7, 06, 59, 06, 05
    0FD8  db 00, C7, 06, 5B, 06, 05, 00, C3, C6, 06, 52, 06, 00, 83, 3E, 59
    0FE8  db 06, 05, 75, 03, E8, 72, 00, C3

;----------------------------------------------------------------------------
sub_0FF0:
    0FF0  mov word ptr [0x663], 0xffff                
    0FF6  mov word ptr [0x661], 0xffff                
    0FFC  ret                                         

;----------------------------------------------------------------------------
sub_0FFD:
    0FFD  mov word ptr [0x661], 0                     
    1003  ret                                         

;----------------------------------------------------------------------------
sub_1004:
    1004  mov byte ptr [0x653], 0xff                  
    1009  ret                                         

;----------------------------------------------------------------------------
sub_100A:
    100A  mov byte ptr [0x653], 0                     
    100F  ret                                         

;----------------------------------------------------------------------------
sub_1010:
    1010  mov byte ptr [0x654], 0xff                  
    1015  ret                                         

;----------------------------------------------------------------------------
sub_1016:
    1016  mov byte ptr [0x654], 0                     
    101B  ret                                         

;----------------------------------------------------------------------------
sub_101C:
    101C  mov byte ptr [0x655], 0xff                  
    1021  jmp L_1100                                  

;----------------------------------------------------------------------------
sub_1024:
    1024  mov byte ptr [0x655], 0                     
    1029  ret                                         

;----------------------------------------------------------------------------
sub_102A:
    102A  cmp byte ptr [0x657], 0xff                  
    102F  je L_1032                                   
    1031  ret                                         
L_1032:
    1032  not word ptr [0x669]                        
    1036  mov byte ptr [0x657], 0                     
    103B  ret                                         

;----------------------------------------------------------------------------
sub_103C:
    103C  mov byte ptr [0x657], 0xff                  
    1041  ret                                         

;----------------------------------------------------------------------------
sub_1042:
    1042  cmp byte ptr [0x656], 0xff                  
    1047  je L_104A                                   
    1049  ret                                         
L_104A:
    104A  not word ptr [0x667]                        
    104E  mov byte ptr [0x656], 0                     
    1053  ret                                         

;----------------------------------------------------------------------------
sub_1054:
    1054  mov byte ptr [0x656], 0xff                  
    1059  ret                                         

;----------------------------------------------------------------------------
sub_105A:
    105A  mov word ptr [0x665], 0xffff                
    1060  ret                                         

;----------------------------------------------------------------------------
sub_1061:
    1061  mov word ptr [0x659], 0xffff                
    1067  cmp byte ptr [0x64d], 0                     
    106C  je L_107A                                   
    106E  mov word ptr [0x659], 2                     
    1074  mov word ptr [0x65b], 2                     
L_107A:
    107A  cmp byte ptr [0x64e], 0                     
    107F  je L_108D                                   
    1081  mov word ptr [0x659], 6                     
    1087  mov word ptr [0x65b], 6                     
L_108D:
    108D  cmp byte ptr [0x64b], 0                     
    1092  je L_10A0                                   
    1094  mov word ptr [0x659], 4                     
    109A  mov word ptr [0x65b], 4                     
L_10A0:
    10A0  cmp byte ptr [0x64c], 0                     
    10A5  je L_10B3                                   
    10A7  mov word ptr [0x659], 0                     
    10AD  mov word ptr [0x65b], 0                     
L_10B3:
    10B3  cmp byte ptr [0x64f], 0                     
    10B8  je L_10C6                                   
    10BA  mov word ptr [0x659], 1                     
    10C0  mov word ptr [0x65b], 1                     
L_10C6:
    10C6  cmp byte ptr [0x650], 0                     
    10CB  je L_10D9                                   
    10CD  mov word ptr [0x659], 3                     
    10D3  mov word ptr [0x65b], 3                     
L_10D9:
    10D9  cmp byte ptr [0x651], 0                     
    10DE  je L_10EC                                   
    10E0  mov word ptr [0x659], 7                     
    10E6  mov word ptr [0x65b], 7                     
L_10EC:
    10EC  cmp byte ptr [0x652], 0                     
    10F1  je L_10FF                                   
    10F3  mov word ptr [0x659], 5                     
    10F9  mov word ptr [0x65b], 5                     
L_10FF:
    10FF  ret                                         
L_1100:
    1100  cmp byte ptr [0x653], 0xff                  
    1105  je L_1108                                   
    1107  ret                                         
L_1108:
    1108  cmp byte ptr [0x654], 0xff                  
    110D  je L_1110                                   
    110F  ret                                         
L_1110:
    1110  cmp byte ptr [0x655], 0xff                  
    1115  je L_1118                                   
    1117  ret                                         
L_1118:
    1118  mov ax, 0x40                                
    111B  mov ds, ax                                  
    111D  mov word ptr [0x72], 0x1234                 
    1123  ljmp L_F000                                 

;----------------------------------------------------------------------------
sub_1128:
    1128  cmp byte ptr [0x653], 0xff                  
    112D  je L_1130                                   
    112F  ret                                         
L_1130:
    1130  cmp byte ptr [0x64b], 0xff                  
    1135  jne L_1155                                  
    1137  inc byte ptr [0x673]                        
    113B  cmp byte ptr [0x673], 0x2f                  
    1140  jne L_1147                                  
    1142  mov byte ptr [0x673], 0x2e                  
L_1147:
    1147  push dx                                     
    1148  mov dx, 0x3d4                               
    114B  mov al, 2                                   
    114D  out dx, al                                  
    114E  mov al, byte ptr [0x673]                    
    1151  inc dx                                      
    1152  out dx, al                                  
    1153  pop dx                                      
    1154  ret                                         
L_1155:
    1155  cmp byte ptr [0x64c], 0xff                  
    115A  jne L_117A                                  
    115C  dec byte ptr [0x673]                        
    1160  cmp byte ptr [0x673], 0x29                  
    1165  jne L_116C                                  
    1167  mov byte ptr [0x673], 0x2a                  
L_116C:
    116C  push dx                                     
    116D  mov dx, 0x3d4                               
    1170  mov al, 2                                   
    1172  out dx, al                                  
    1173  mov al, byte ptr [0x673]                    
    1176  inc dx                                      
    1177  out dx, al                                  
    1178  pop dx                                      
    1179  ret                                         
L_117A:
    117A  ret                                         

;----------------------------------------------------------------------------
sub_117B:
    117B  push bp                                     
    117C  mov bp, sp                                  
    117E  push ds                                     
    117F  mov si, word ptr [bp + 4]                   
    1182  mov cx, word ptr [0x674]                    
    1186  mov ds, cx                                  
    1188  mov al, byte ptr [si]                       
    118A  mov ah, 0                                   
    118C  pop ds                                      
    118D  pop bp                                      
    118E  ret                                         

;----------------------------------------------------------------------------
sub_118F:
    118F  push bp                                     
    1190  mov bp, sp                                  
    1192  push ds                                     
    1193  mov di, word ptr [bp + 4]                   
    1196  mov bx, word ptr [bp + 6]                   
    1199  mov cx, word ptr [0x674]                    
    119D  mov ds, cx                                  
    119F  mov byte ptr [di], bl                       
    11A1  pop ds                                      
    11A2  pop bp                                      
    11A3  ret                                         

;----------------------------------------------------------------------------
sub_11A4:
    11A4  push bp                                     
    11A5  sub sp, 4                                   
    11A8  mov bp, sp                                  
    11AA  mov word ptr [bp + 2], 0                    
L_11AF:
    11AF  mov ax, word ptr [bp + 8]                   
    11B2  mov si, word ptr [bp + 2]                   
    11B5  add si, ax                                  
    11B7  cmp byte ptr [si], 0                        
    11BA  je L_11DF                                   
    11BC  mov bx, word ptr [bp + 2]                   
    11BF  inc word ptr [bp + 2]                       
    11C2  mov si, ax                                  
    11C4  add si, bx                                  
    11C6  mov al, byte ptr [si]                       
    11C8  xor ah, ah                                  
    11CA  push word ptr [bp + 0xe]                    
    11CD  push word ptr [bp + 0xc]                    
    11D0  push word ptr [bp + 0xa]                    
    11D3  push ax                                     
    11D4  call sub_11E4                               
    11D7  mov sp, bp                                  
    11D9  add word ptr [bp + 0xa], 0xc                
    11DD  jmp L_11AF                                  
L_11DF:
    11DF  add sp, 4                                   
    11E2  pop bp                                      
    11E3  ret                                         

;----------------------------------------------------------------------------
sub_11E4:
    11E4  push bp                                     
    11E5  mov bp, sp                                  
    11E7  mov ax, word ptr [bp + 4]                   
    11EA  jmp L_15A3                                  
L_11ED:
    11ED  push word ptr [bp + 0xa]                    
    11F0  mov ax, 0x6b6                               
    11F3  push ax                                     
    11F4  push word ptr [bp + 8]                      
    11F7  push word ptr [bp + 6]                      
    11FA  call sub_08E5                               
    11FD  mov sp, bp                                  
    11FF  jmp L_15B8                                  
L_1202:
    1202  push word ptr [bp + 0xa]                    
    1205  mov ax, 0x6dd                               
    1208  push ax                                     
    1209  push word ptr [bp + 8]                      
    120C  push word ptr [bp + 6]                      
    120F  call sub_08E5                               
    1212  mov sp, bp                                  
    1214  jmp L_15B8                                  
L_1217:
    1217  push word ptr [bp + 0xa]                    
    121A  mov ax, 0x704                               
    121D  push ax                                     
    121E  push word ptr [bp + 8]                      
    1221  push word ptr [bp + 6]                      
    1224  call sub_08E5                               
    1227  mov sp, bp                                  
    1229  jmp L_15B8                                  
L_122C:
    122C  push word ptr [bp + 0xa]                    
    122F  mov ax, 0x72b                               
    1232  push ax                                     
    1233  push word ptr [bp + 8]                      
    1236  push word ptr [bp + 6]                      
    1239  call sub_08E5                               
    123C  mov sp, bp                                  
    123E  jmp L_15B8                                  
L_1241:
    1241  push word ptr [bp + 0xa]                    
    1244  mov ax, 0x752                               
    1247  push ax                                     
    1248  push word ptr [bp + 8]                      
    124B  push word ptr [bp + 6]                      
    124E  call sub_08E5                               
    1251  mov sp, bp                                  
    1253  jmp L_15B8                                  
L_1256:
    1256  push word ptr [bp + 0xa]                    
    1259  mov ax, 0x779                               
    125C  push ax                                     
    125D  push word ptr [bp + 8]                      
    1260  push word ptr [bp + 6]                      
    1263  call sub_08E5                               
    1266  mov sp, bp                                  
    1268  jmp L_15B8                                  
L_126B:
    126B  push word ptr [bp + 0xa]                    
    126E  mov ax, 0x7a0                               
    1271  push ax                                     
    1272  push word ptr [bp + 8]                      
    1275  push word ptr [bp + 6]                      
    1278  call sub_08E5                               
    127B  mov sp, bp                                  
    127D  jmp L_15B8                                  
L_1280:
    1280  push word ptr [bp + 0xa]                    
    1283  mov ax, 0x7c7                               
    1286  push ax                                     
    1287  push word ptr [bp + 8]                      
    128A  push word ptr [bp + 6]                      
    128D  call sub_08E5                               
    1290  mov sp, bp                                  
    1292  jmp L_15B8                                  
L_1295:
    1295  push word ptr [bp + 0xa]                    
    1298  mov ax, 0x7ee                               
    129B  push ax                                     
    129C  push word ptr [bp + 8]                      
    129F  push word ptr [bp + 6]                      
    12A2  call sub_08E5                               
    12A5  mov sp, bp                                  
    12A7  jmp L_15B8                                  
L_12AA:
    12AA  push word ptr [bp + 0xa]                    
    12AD  mov ax, 0x815                               
    12B0  push ax                                     
    12B1  push word ptr [bp + 8]                      
    12B4  push word ptr [bp + 6]                      
    12B7  call sub_08E5                               
    12BA  mov sp, bp                                  
    12BC  jmp L_15B8                                  
L_12BF:
    12BF  push word ptr [bp + 0xa]                    
    12C2  mov ax, 0x83c                               
    12C5  push ax                                     
    12C6  push word ptr [bp + 8]                      
    12C9  push word ptr [bp + 6]                      
    12CC  call sub_08E5                               
    12CF  mov sp, bp                                  
    12D1  jmp L_15B8                                  
L_12D4:
    12D4  push word ptr [bp + 0xa]                    
    12D7  mov ax, 0x863                               
    12DA  push ax                                     
    12DB  push word ptr [bp + 8]                      
    12DE  push word ptr [bp + 6]                      
    12E1  call sub_08E5                               
    12E4  mov sp, bp                                  
    12E6  jmp L_15B8                                  
L_12E9:
    12E9  push word ptr [bp + 0xa]                    
    12EC  mov ax, 0x88a                               
    12EF  push ax                                     
    12F0  push word ptr [bp + 8]                      
    12F3  push word ptr [bp + 6]                      
    12F6  call sub_08E5                               
    12F9  mov sp, bp                                  
    12FB  jmp L_15B8                                  
L_12FE:
    12FE  push word ptr [bp + 0xa]                    
    1301  mov ax, 0x8b1                               
    1304  push ax                                     
    1305  push word ptr [bp + 8]                      
    1308  push word ptr [bp + 6]                      
    130B  call sub_08E5                               
    130E  mov sp, bp                                  
    1310  jmp L_15B8                                  
L_1313:
    1313  push word ptr [bp + 0xa]                    
    1316  mov ax, 0x8d8                               
    1319  push ax                                     
    131A  push word ptr [bp + 8]                      
    131D  push word ptr [bp + 6]                      
    1320  call sub_08E5                               
    1323  mov sp, bp                                  
    1325  jmp L_15B8                                  
L_1328:
    1328  push word ptr [bp + 0xa]                    
    132B  mov ax, 0x8ff                               
    132E  push ax                                     
    132F  push word ptr [bp + 8]                      
    1332  push word ptr [bp + 6]                      
    1335  call sub_08E5                               
    1338  mov sp, bp                                  
    133A  jmp L_15B8                                  
L_133D:
    133D  push word ptr [bp + 0xa]                    
    1340  mov ax, 0x926                               
    1343  push ax                                     
    1344  push word ptr [bp + 8]                      
    1347  push word ptr [bp + 6]                      
    134A  call sub_08E5                               
    134D  mov sp, bp                                  
    134F  jmp L_15B8                                  
L_1352:
    1352  push word ptr [bp + 0xa]                    
    1355  mov ax, 0x94d                               
    1358  push ax                                     
    1359  push word ptr [bp + 8]                      
    135C  push word ptr [bp + 6]                      
    135F  call sub_08E5                               
    1362  mov sp, bp                                  
    1364  jmp L_15B8                                  
L_1367:
    1367  push word ptr [bp + 0xa]                    
    136A  mov ax, 0x974                               
    136D  push ax                                     
    136E  push word ptr [bp + 8]                      
    1371  push word ptr [bp + 6]                      
    1374  call sub_08E5                               
    1377  mov sp, bp                                  
    1379  jmp L_15B8                                  
L_137C:
    137C  push word ptr [bp + 0xa]                    
    137F  mov ax, 0x99b                               
    1382  push ax                                     
    1383  push word ptr [bp + 8]                      
    1386  push word ptr [bp + 6]                      
    1389  call sub_08E5                               
    138C  mov sp, bp                                  
    138E  jmp L_15B8                                  
L_1391:
    1391  push word ptr [bp + 0xa]                    
    1394  mov ax, 0x9c2                               
    1397  push ax                                     
    1398  push word ptr [bp + 8]                      
    139B  push word ptr [bp + 6]                      
    139E  call sub_08E5                               
    13A1  mov sp, bp                                  
    13A3  jmp L_15B8                                  
L_13A6:
    13A6  push word ptr [bp + 0xa]                    
    13A9  mov ax, 0x9e9                               
    13AC  push ax                                     
    13AD  push word ptr [bp + 8]                      
    13B0  push word ptr [bp + 6]                      
    13B3  call sub_08E5                               
    13B6  mov sp, bp                                  
    13B8  jmp L_15B8                                  
L_13BB:
    13BB  push word ptr [bp + 0xa]                    
    13BE  mov ax, 0xa10                               
    13C1  push ax                                     
    13C2  push word ptr [bp + 8]                      
    13C5  push word ptr [bp + 6]                      
    13C8  call sub_08E5                               
    13CB  mov sp, bp                                  
    13CD  jmp L_15B8                                  
L_13D0:
    13D0  push word ptr [bp + 0xa]                    
    13D3  mov ax, 0xa37                               
    13D6  push ax                                     
    13D7  push word ptr [bp + 8]                      
    13DA  push word ptr [bp + 6]                      
    13DD  call sub_08E5                               
    13E0  mov sp, bp                                  
    13E2  jmp L_15B8                                  
L_13E5:
    13E5  push word ptr [bp + 0xa]                    
    13E8  mov ax, 0xa5e                               
    13EB  push ax                                     
    13EC  push word ptr [bp + 8]                      
    13EF  push word ptr [bp + 6]                      
    13F2  call sub_08E5                               
    13F5  mov sp, bp                                  
    13F7  jmp L_15B8                                  
L_13FA:
    13FA  push word ptr [bp + 0xa]                    
    13FD  mov ax, 0xa85                               
    1400  push ax                                     
    1401  push word ptr [bp + 8]                      
    1404  push word ptr [bp + 6]                      
    1407  call sub_08E5                               
    140A  mov sp, bp                                  
    140C  jmp L_15B8                                  
L_140F:
    140F  push word ptr [bp + 0xa]                    
    1412  mov ax, 0xaac                               
    1415  push ax                                     
    1416  push word ptr [bp + 8]                      
    1419  push word ptr [bp + 6]                      
    141C  call sub_08E5                               
    141F  mov sp, bp                                  
    1421  jmp L_15B8                                  
L_1424:
    1424  push word ptr [bp + 0xa]                    
    1427  mov ax, 0xad3                               
    142A  push ax                                     
    142B  push word ptr [bp + 8]                      
    142E  push word ptr [bp + 6]                      
    1431  call sub_08E5                               
    1434  mov sp, bp                                  
    1436  jmp L_15B8                                  
L_1439:
    1439  push word ptr [bp + 0xa]                    
    143C  mov ax, 0xafa                               
    143F  push ax                                     
    1440  push word ptr [bp + 8]                      
    1443  push word ptr [bp + 6]                      
    1446  call sub_08E5                               
    1449  mov sp, bp                                  
    144B  jmp L_15B8                                  
L_144E:
    144E  push word ptr [bp + 0xa]                    
    1451  mov ax, 0xb21                               
    1454  push ax                                     
    1455  push word ptr [bp + 8]                      
    1458  push word ptr [bp + 6]                      
    145B  call sub_08E5                               
    145E  mov sp, bp                                  
    1460  jmp L_15B8                                  
L_1463:
    1463  push word ptr [bp + 0xa]                    
    1466  mov ax, 0xb48                               
    1469  push ax                                     
    146A  push word ptr [bp + 8]                      
    146D  push word ptr [bp + 6]                      
    1470  call sub_08E5                               
    1473  mov sp, bp                                  
    1475  jmp L_15B8                                  
L_1478:
    1478  push word ptr [bp + 0xa]                    
    147B  mov ax, 0xb6f                               
    147E  push ax                                     
    147F  push word ptr [bp + 8]                      
    1482  push word ptr [bp + 6]                      
    1485  call sub_08E5                               
    1488  mov sp, bp                                  
    148A  jmp L_15B8                                  
L_148D:
    148D  push word ptr [bp + 0xa]                    
    1490  mov ax, 0xb96                               
    1493  push ax                                     
    1494  push word ptr [bp + 8]                      
    1497  push word ptr [bp + 6]                      
    149A  call sub_08E5                               
    149D  mov sp, bp                                  
    149F  jmp L_15B8                                  
L_14A2:
    14A2  push word ptr [bp + 0xa]                    
    14A5  mov ax, 0xbbd                               
    14A8  push ax                                     
    14A9  push word ptr [bp + 8]                      
    14AC  push word ptr [bp + 6]                      
    14AF  call sub_08E5                               
    14B2  mov sp, bp                                  
    14B4  jmp L_15B8                                  
L_14B7:
    14B7  push word ptr [bp + 0xa]                    
    14BA  mov ax, 0xbe4                               
    14BD  push ax                                     
    14BE  push word ptr [bp + 8]                      
    14C1  push word ptr [bp + 6]                      
    14C4  call sub_08E5                               
    14C7  mov sp, bp                                  
    14C9  jmp L_15B8                                  
L_14CC:
    14CC  push word ptr [bp + 0xa]                    
    14CF  mov ax, 0xc0b                               
    14D2  push ax                                     
    14D3  push word ptr [bp + 8]                      
    14D6  push word ptr [bp + 6]                      
    14D9  call sub_08E5                               
    14DC  mov sp, bp                                  
    14DE  jmp L_15B8                                  
L_14E1:
    14E1  push word ptr [bp + 0xa]                    
    14E4  mov ax, 0xc32                               
    14E7  push ax                                     
    14E8  push word ptr [bp + 8]                      
    14EB  push word ptr [bp + 6]                      
    14EE  call sub_08E5                               
    14F1  mov sp, bp                                  
    14F3  jmp L_15B8                                  
L_14F6:
    14F6  push word ptr [bp + 0xa]                    
    14F9  mov ax, 0xc59                               
    14FC  push ax                                     
    14FD  push word ptr [bp + 8]                      
    1500  push word ptr [bp + 6]                      
    1503  call sub_08E5                               
    1506  mov sp, bp                                  
    1508  jmp L_15B8                                  
L_150B:
    150B  push word ptr [bp + 0xa]                    
    150E  mov ax, 0xc80                               
    1511  push ax                                     
    1512  push word ptr [bp + 8]                      
    1515  push word ptr [bp + 6]                      
    1518  call sub_08E5                               
    151B  mov sp, bp                                  
    151D  jmp L_15B8                                  
    1520  db E9, 95, 00
          ; jump table (switch at 15B1, values 32..95, default L_15B6)
          ;   case 32 -> L_150B
          ;   case 33 -> L_15B6
          ;   case 34 -> L_15B6
          ;   case 35 -> L_15B6
          ;   case 36 -> L_15B6
          ;   case 37 -> L_15B6
          ;   case 38 -> L_15B6
          ;   case 39 -> L_15B6
          ;   case 40 -> L_15B6
          ;   case 41 -> L_15B6
          ;   case 42 -> L_15B6
          ;   case 43 -> L_15B6
          ;   case 44 -> L_15B6
          ;   case 45 -> L_15B6
          ;   case 46 -> L_14E1
          ;   case 47 -> L_15B6
          ;   case 48 -> L_140F
          ;   case 49 -> L_1424
          ;   case 50 -> L_1439
          ;   case 51 -> L_144E
          ;   case 52 -> L_1463
          ;   case 53 -> L_1478
          ;   case 54 -> L_148D
          ;   case 55 -> L_14A2
          ;   case 56 -> L_14B7
          ;   case 57 -> L_14CC
          ;   case 58 -> L_15B6
          ;   case 59 -> L_15B6
          ;   case 60 -> L_15B6
          ;   case 61 -> L_15B6
          ;   case 62 -> L_15B6
          ;   case 63 -> L_15B6
          ;   case 64 -> L_15B6
          ;   case 65 -> L_11ED
          ;   case 66 -> L_1202
          ;   case 67 -> L_1217
          ;   case 68 -> L_122C
          ;   case 69 -> L_1241
          ;   case 70 -> L_1256
          ;   case 71 -> L_126B
          ;   case 72 -> L_1280
          ;   case 73 -> L_1295
          ;   case 74 -> L_12AA
          ;   case 75 -> L_12BF
          ;   case 76 -> L_12D4
          ;   case 77 -> L_12E9
          ;   case 78 -> L_12FE
          ;   case 79 -> L_1313
          ;   case 80 -> L_1328
          ;   case 81 -> L_133D
          ;   case 82 -> L_1352
          ;   case 83 -> L_1367
          ;   case 84 -> L_137C
          ;   case 85 -> L_1391
          ;   case 86 -> L_13A6
          ;   case 87 -> L_13BB
          ;   case 88 -> L_13D0
          ;   case 89 -> L_13E5
          ;   case 90 -> L_13FA
          ;   case 91 -> L_15B6
          ;   case 92 -> L_15B6
          ;   case 93 -> L_15B6
          ;   case 94 -> L_15B6
          ;   case 95 -> L_14F6
L_15A3:
    15A3  mov si, ax                                  
    15A5  sub si, 0x20                                
    15A8  jb L_15B6                                   
    15AA  cmp si, 0x40                                
    15AD  jae L_15B6                                  
    15AF  shl si, 1                                   
    15B1  jmp word ptr cs:[si + 0x1523]               
L_15B6:
    15B6  jmp L_15B8                                  
L_15B8:
    15B8  pop bp                                      
    15B9  ret                                         

;----------------------------------------------------------------------------
sub_15BA:
    15BA  push bp                                     
    15BB  sub sp, 6                                   
    15BE  mov bp, sp                                  
    15C0  mov ax, word ptr [bp + 0x10]                
    15C3  dec ax                                      
    15C4  mov bx, 0xc                                 
    15C7  imul bx                                     
    15C9  add ax, word ptr [bp + 0xc]                 
    15CC  mov word ptr [bp + 4], ax                   
L_15CF:
    15CF  mov ax, word ptr [bp + 0x10]                
    15D2  test ax, ax                                 
    15D4  jle L_1612                                  
    15D6  mov ax, word ptr [bp + 0xa]                 
    15D9  mov bx, 0xa                                 
    15DC  cdq                                         
    15DD  idiv bx                                     
    15DF  cmp word ptr [bp + 0x10], 1                 
    15E3  mov word ptr [bp + 2], dx                   
    15E6  jg L_15EC                                   
    15E8  test dx, dx                                 
    15EA  je L_15FD                                   
L_15EC:
    15EC  push word ptr [bp + 0x12]                   
    15EF  push word ptr [bp + 0xe]                    
    15F2  push word ptr [bp + 4]                      
    15F5  push word ptr [bp + 2]                      
    15F8  call sub_1681                               
    15FB  mov sp, bp                                  
L_15FD:
    15FD  mov ax, word ptr [bp + 0xa]                 
    1600  mov bx, 0xa                                 
    1603  cdq                                         
    1604  idiv bx                                     
    1606  mov word ptr [bp + 0xa], ax                 
    1609  dec word ptr [bp + 0x10]                    
    160C  sub word ptr [bp + 4], 0xc                  
    1610  jmp L_15CF                                  
L_1612:
    1612  add sp, 6                                   
    1615  pop bp                                      
    1616  ret                                         

;----------------------------------------------------------------------------
sub_1617:
    1617  push bp                                     
    1618  sub sp, 8                                   
    161B  mov bp, sp                                  
    161D  mov ax, word ptr [bp + 0x14]                
    1620  dec ax                                      
    1621  mov bx, 0xc                                 
    1624  imul bx                                     
    1626  add ax, word ptr [bp + 0x10]                
    1629  mov word ptr [bp + 6], ax                   
L_162C:
    162C  mov ax, word ptr [bp + 0x14]                
    162F  test ax, ax                                 
    1631  jle L_167C                                  
    1633  mov ax, word ptr [bp + 0xe]                 
    1636  mov bx, word ptr [bp + 0xc]                 
    1639  xor cx, cx                                  
    163B  mov dx, 0xa                                 
    163E  call sub_8C7D                               
    1641  cmp word ptr [bp + 0x14], 1                 
    1645  mov word ptr [bp + 4], dx                   
    1648  jg L_164E                                   
    164A  test dx, dx                                 
    164C  je L_165F                                   
L_164E:
    164E  push word ptr [bp + 0x16]                   
    1651  push word ptr [bp + 0x12]                   
    1654  push word ptr [bp + 6]                      
    1657  push word ptr [bp + 4]                      
    165A  call sub_1681                               
    165D  mov sp, bp                                  
L_165F:
    165F  mov ax, word ptr [bp + 0xe]                 
    1662  mov bx, word ptr [bp + 0xc]                 
    1665  xor cx, cx                                  
    1667  mov dx, 0xa                                 
    166A  call sub_8C7D                               
    166D  mov word ptr [bp + 0xe], ax                 
    1670  mov word ptr [bp + 0xc], bx                 
    1673  dec word ptr [bp + 0x14]                    
    1676  sub word ptr [bp + 6], 0xc                  
    167A  jmp L_162C                                  
L_167C:
    167C  add sp, 8                                   
    167F  pop bp                                      
    1680  ret                                         

;----------------------------------------------------------------------------
sub_1681:
    1681  push bp                                     
    1682  mov bp, sp                                  
    1684  mov ax, word ptr [bp + 4]                   
    1687  jmp L_176D                                  
L_168A:
    168A  push word ptr [bp + 0xa]                    
    168D  mov ax, 0xaac                               
    1690  push ax                                     
    1691  push word ptr [bp + 8]                      
    1694  push word ptr [bp + 6]                      
    1697  call sub_08E5                               
    169A  mov sp, bp                                  
    169C  jmp L_177D                                  
L_169F:
    169F  push word ptr [bp + 0xa]                    
    16A2  mov ax, 0xad3                               
    16A5  push ax                                     
    16A6  push word ptr [bp + 8]                      
    16A9  push word ptr [bp + 6]                      
    16AC  call sub_08E5                               
    16AF  mov sp, bp                                  
    16B1  jmp L_177D                                  
L_16B4:
    16B4  push word ptr [bp + 0xa]                    
    16B7  mov ax, 0xafa                               
    16BA  push ax                                     
    16BB  push word ptr [bp + 8]                      
    16BE  push word ptr [bp + 6]                      
    16C1  call sub_08E5                               
    16C4  mov sp, bp                                  
    16C6  jmp L_177D                                  
L_16C9:
    16C9  push word ptr [bp + 0xa]                    
    16CC  mov ax, 0xb21                               
    16CF  push ax                                     
    16D0  push word ptr [bp + 8]                      
    16D3  push word ptr [bp + 6]                      
    16D6  call sub_08E5                               
    16D9  mov sp, bp                                  
    16DB  jmp L_177D                                  
L_16DE:
    16DE  push word ptr [bp + 0xa]                    
    16E1  mov ax, 0xb48                               
    16E4  push ax                                     
    16E5  push word ptr [bp + 8]                      
    16E8  push word ptr [bp + 6]                      
    16EB  call sub_08E5                               
    16EE  mov sp, bp                                  
    16F0  jmp L_177D                                  
L_16F3:
    16F3  push word ptr [bp + 0xa]                    
    16F6  mov ax, 0xb6f                               
    16F9  push ax                                     
    16FA  push word ptr [bp + 8]                      
    16FD  push word ptr [bp + 6]                      
    1700  call sub_08E5                               
    1703  mov sp, bp                                  
    1705  jmp L_177D                                  
L_1707:
    1707  push word ptr [bp + 0xa]                    
    170A  mov ax, 0xb96                               
    170D  push ax                                     
    170E  push word ptr [bp + 8]                      
    1711  push word ptr [bp + 6]                      
    1714  call sub_08E5                               
    1717  mov sp, bp                                  
    1719  jmp L_177D                                  
L_171B:
    171B  push word ptr [bp + 0xa]                    
    171E  mov ax, 0xbbd                               
    1721  push ax                                     
    1722  push word ptr [bp + 8]                      
    1725  push word ptr [bp + 6]                      
    1728  call sub_08E5                               
    172B  mov sp, bp                                  
    172D  jmp L_177D                                  
L_172F:
    172F  push word ptr [bp + 0xa]                    
    1732  mov ax, 0xbe4                               
    1735  push ax                                     
    1736  push word ptr [bp + 8]                      
    1739  push word ptr [bp + 6]                      
    173C  call sub_08E5                               
    173F  mov sp, bp                                  
    1741  jmp L_177D                                  
L_1743:
    1743  push word ptr [bp + 0xa]                    
    1746  mov ax, 0xc0b                               
    1749  push ax                                     
    174A  push word ptr [bp + 8]                      
    174D  push word ptr [bp + 6]                      
    1750  call sub_08E5                               
    1753  mov sp, bp                                  
    1755  jmp L_177D                                  
    1757  db EB, 24
          ; jump table (switch at 1776, values 0..9, default L_177B)
          ;   case 0 -> L_168A
          ;   case 1 -> L_169F
          ;   case 2 -> L_16B4
          ;   case 3 -> L_16C9
          ;   case 4 -> L_16DE
          ;   case 5 -> L_16F3
          ;   case 6 -> L_1707
          ;   case 7 -> L_171B
          ;   case 8 -> L_172F
          ;   case 9 -> L_1743
L_176D:
    176D  mov si, ax                                  
    176F  cmp si, 0xa                                 
    1772  jae L_177B                                  
    1774  shl si, 1                                   
    1776  jmp word ptr cs:[si + 0x1759]               
L_177B:
    177B  jmp L_177D                                  
L_177D:
    177D  pop bp                                      
    177E  ret                                         

;----------------------------------------------------------------------------
sub_177F:
    177F  push bp                                     
    1780  sub sp, 8                                   
    1783  mov bp, sp                                  
    1785  mov ax, word ptr [0xda7]                    
    1788  inc ax                                      
    1789  mov word ptr [bp], ax                       
    178C  mov word ptr [0xda7], ax                    
    178F  call sub_17C1                               
    1792  mov bx, word ptr [bp]                       
    1795  add bx, ax                                  
    1797  and bx, 0xff                                
    179B  mov ax, word ptr [bp + 0xc]                 
    179E  inc ax                                      
    179F  mov cl, byte ptr [bx + 0xca7]               
    17A3  xor ch, ch                                  
    17A5  mov word ptr [bp + 2], ax                   
    17A8  mov word ptr [bp + 0xc], ax                 
    17AB  mov ax, cx                                  
    17AD  mov dx, word ptr [bp + 2]                   
    17B0  imul dx                                     
    17B2  mov cl, 8                                   
    17B4  sar ax, cl                                  
    17B6  and ax, 0xff                                
    17B9  mov word ptr [bp + 6], bx                   
    17BC  add sp, 8                                   
    17BF  pop bp                                      
    17C0  ret                                         

;----------------------------------------------------------------------------
sub_17C1:
    17C1  push bp                                     
    17C2  sub sp, 6                                   
    17C5  mov bp, sp                                  
    17C7  mov ax, word ptr [0x674]                    
    17CA  mov word ptr [0x674], 0x40                  
    17D0  mov bx, 0x6c                                
    17D3  push bx                                     
    17D4  mov word ptr [bp + 4], ax                   
    17D7  call sub_117B                               
    17DA  mov sp, bp                                  
    17DC  mov bx, word ptr [bp + 4]                   
    17DF  mov word ptr [bp + 2], ax                   
    17E2  mov word ptr [0x674], bx                    
    17E6  add sp, 6                                   
    17E9  pop bp                                      
    17EA  ret                                         

;----------------------------------------------------------------------------
sub_17EB:
    17EB  push es                                     
    17EC  push bp                                     
    17ED  mov ax, 0xb800                              
    17F0  mov es, ax                                  
    17F2  mov di, 0                                   
    17F5  mov si, 0xdac                               
L_17F8:
    17F8  mov al, byte ptr [si]                       
    17FA  cmp al, 0xfe                                
    17FC  je L_180C                                   
    17FE  mov byte ptr es:[di], al                    
    1801  inc di                                      
    1802  inc si                                      
    1803  cmp di, 0x4000                              
    1807  jne L_17F8                                  
    1809  jmp L_1823                                  
    180B  db 90
L_180C:
    180C  inc si                                      
    180D  mov bl, byte ptr [si]                       
    180F  inc si                                      
    1810  mov al, byte ptr [si]                       
    1812  inc si                                      
L_1813:
    1813  mov byte ptr es:[di], al                    
    1816  inc di                                      
    1817  cmp di, 0x4000                              
    181B  je L_1823                                   
    181D  dec bl                                      
    181F  jne L_1813                                  
    1821  jmp L_17F8                                  
L_1823:
    1823  pop bp                                      
    1824  pop es                                      
    1825  ret                                         

;----------------------------------------------------------------------------
sub_1826:
    1826  push bp                                     
    1827  sub sp, 6                                   
    182A  mov bp, sp                                  
    182C  int 0x61                                    
    182E  push ax                                     
    182F  push ax                                     
    1830  mov ax, 0xf                                 
    1833  push ax                                     
    1834  mov ax, 4                                   
    1837  push ax                                     
    1838  mov ax, 0x1950                              
    183B  push ax                                     
    183C  mov ax, 0x1913                              
    183F  push ax                                     
    1840  mov ax, 0x18d6                              
    1843  push ax                                     
    1844  mov ax, 1                                   
    1847  push ax                                     
    1848  call sub_0754                               
    184B  mov sp, bp                                  
    184D  xor ax, ax                                  
    184F  push ax                                     
    1850  push ax                                     
    1851  mov ax, 0xf                                 
    1854  push ax                                     
    1855  mov ax, 4                                   
    1858  push ax                                     
    1859  mov ax, 0x1c68                              
    185C  push ax                                     
    185D  mov ax, 0x1913                              
    1860  push ax                                     
    1861  mov ax, 0x18d6                              
    1864  push ax                                     
    1865  mov ax, 2                                   
    1868  push ax                                     
    1869  call sub_0754                               
    186C  mov sp, bp                                  
    186E  xor ax, ax                                  
    1870  push ax                                     
    1871  push ax                                     
    1872  mov ax, 0xf                                 
    1875  push ax                                     
    1876  mov ax, 4                                   
    1879  push ax                                     
    187A  mov ax, 0x1ca4                              
    187D  push ax                                     
    187E  mov ax, 0x1913                              
    1881  push ax                                     
    1882  mov ax, 0x18d6                              
    1885  push ax                                     
    1886  mov ax, 3                                   
    1889  push ax                                     
    188A  call sub_0754                               
    188D  mov sp, bp                                  
    188F  xor ax, ax                                  
    1891  push ax                                     
    1892  push ax                                     
    1893  mov ax, 0xf                                 
    1896  push ax                                     
    1897  mov ax, 4                                   
    189A  push ax                                     
    189B  mov ax, 0x1ce0                              
    189E  push ax                                     
    189F  mov ax, 0x1913                              
    18A2  push ax                                     
    18A3  mov ax, 0x18d6                              
    18A6  push ax                                     
    18A7  mov ax, 4                                   
    18AA  push ax                                     
    18AB  call sub_0754                               
    18AE  mov sp, bp                                  
    18B0  xor ax, ax                                  
    18B2  push ax                                     
    18B3  push ax                                     
    18B4  mov ax, 0xf                                 
    18B7  push ax                                     
    18B8  mov ax, 4                                   
    18BB  push ax                                     
    18BC  mov ax, 0x1d1c                              
    18BF  push ax                                     
    18C0  mov ax, 0x1913                              
    18C3  push ax                                     
    18C4  mov ax, 0x18d6                              
    18C7  push ax                                     
    18C8  mov ax, 5                                   
    18CB  push ax                                     
    18CC  call sub_0754                               
    18CF  mov sp, bp                                  
    18D1  xor ax, ax                                  
    18D3  push ax                                     
    18D4  push ax                                     
    18D5  mov ax, 0xf                                 
    18D8  push ax                                     
    18D9  mov ax, 4                                   
    18DC  push ax                                     
    18DD  mov ax, 0x1d58                              
    18E0  push ax                                     
    18E1  mov ax, 0x1913                              
    18E4  push ax                                     
    18E5  mov ax, 0x18d6                              
    18E8  push ax                                     
    18E9  mov ax, 6                                   
    18EC  push ax                                     
    18ED  call sub_0754                               
    18F0  mov sp, bp                                  
    18F2  xor ax, ax                                  
    18F4  push ax                                     
    18F5  push ax                                     
    18F6  mov ax, 0xf                                 
    18F9  push ax                                     
    18FA  mov ax, 4                                   
    18FD  push ax                                     
    18FE  mov ax, 0x1d94                              
    1901  push ax                                     
    1902  mov ax, 0x1913                              
    1905  push ax                                     
    1906  mov ax, 0x18d6                              
    1909  push ax                                     
    190A  mov ax, 7                                   
    190D  push ax                                     
    190E  call sub_0754                               
    1911  mov sp, bp                                  
    1913  xor ax, ax                                  
    1915  push ax                                     
    1916  push ax                                     
    1917  mov ax, 0xf                                 
    191A  push ax                                     
    191B  mov ax, 4                                   
    191E  push ax                                     
    191F  mov ax, 0x2598                              
    1922  push ax                                     
    1923  mov ax, 0x1e0d                              
    1926  push ax                                     
    1927  mov ax, 0x1dd0                              
    192A  push ax                                     
    192B  mov ax, 8                                   
    192E  push ax                                     
    192F  call sub_0754                               
    1932  mov sp, bp                                  
    1934  xor ax, ax                                  
    1936  push ax                                     
    1937  push ax                                     
    1938  mov ax, 0xf                                 
    193B  push ax                                     
    193C  mov ax, 4                                   
    193F  push ax                                     
    1940  mov ax, 0x25d4                              
    1943  push ax                                     
    1944  mov ax, 0x1e0d                              
    1947  push ax                                     
    1948  mov ax, 0x1dd0                              
    194B  push ax                                     
    194C  mov ax, 9                                   
    194F  push ax                                     
    1950  call sub_0754                               
    1953  mov sp, bp                                  
    1955  xor ax, ax                                  
    1957  push ax                                     
    1958  push ax                                     
    1959  mov ax, 0xf                                 
    195C  push ax                                     
    195D  mov ax, 4                                   
    1960  push ax                                     
    1961  mov ax, 0x2610                              
    1964  push ax                                     
    1965  mov ax, 0x1e0d                              
    1968  push ax                                     
    1969  mov ax, 0x1dd0                              
    196C  push ax                                     
    196D  mov ax, 0xa                                 
    1970  push ax                                     
    1971  call sub_0754                               
    1974  mov sp, bp                                  
    1976  xor ax, ax                                  
    1978  push ax                                     
    1979  push ax                                     
    197A  mov ax, 0xf                                 
    197D  push ax                                     
    197E  mov ax, 4                                   
    1981  push ax                                     
    1982  mov ax, 0x264c                              
    1985  push ax                                     
    1986  mov ax, 0x1e0d                              
    1989  push ax                                     
    198A  mov ax, 0x1dd0                              
    198D  push ax                                     
    198E  mov ax, 0xb                                 
    1991  push ax                                     
    1992  call sub_0754                               
    1995  mov sp, bp                                  
    1997  xor ax, ax                                  
    1999  push ax                                     
    199A  push ax                                     
    199B  mov ax, 0xf                                 
    199E  push ax                                     
    199F  mov ax, 4                                   
    19A2  push ax                                     
    19A3  mov ax, 0x2688                              
    19A6  push ax                                     
    19A7  mov ax, 0x1e0d                              
    19AA  push ax                                     
    19AB  mov ax, 0x1dd0                              
    19AE  push ax                                     
    19AF  mov ax, 0xc                                 
    19B2  push ax                                     
    19B3  call sub_0754                               
    19B6  mov sp, bp                                  
    19B8  xor ax, ax                                  
    19BA  push ax                                     
    19BB  push ax                                     
    19BC  mov ax, 0xf                                 
    19BF  push ax                                     
    19C0  mov ax, 4                                   
    19C3  push ax                                     
    19C4  mov ax, 0x26c4                              
    19C7  push ax                                     
    19C8  mov ax, 0x1e0d                              
    19CB  push ax                                     
    19CC  mov ax, 0x1dd0                              
    19CF  push ax                                     
    19D0  mov ax, 0xd                                 
    19D3  push ax                                     
    19D4  call sub_0754                               
    19D7  mov sp, bp                                  
    19D9  call sub_20F6                               
    19DC  mov word ptr [bp + 4], 0                    
L_19E1:
    19E1  mov ax, word ptr [bp + 4]                   
    19E4  cmp ax, 6                                   
    19E7  jge L_19FE                                  
    19E9  shl ax, 1                                   
    19EB  mov si, ax                                  
    19ED  mov word ptr [si + 0x16cc], 0               
    19F3  mov word ptr [si + 0x16d8], 1               
    19F9  inc word ptr [bp + 4]                       
    19FC  jmp L_19E1                                  
L_19FE:
    19FE  add sp, 6                                   
    1A01  pop bp                                      
    1A02  ret                                         

;----------------------------------------------------------------------------
sub_1A03:
    1A03  push bp                                     
    1A04  mov bp, sp                                  
    1A06  int 0xf3                                    
    1A08  push ax                                     
    1A09  push ax                                     
    1A0A  mov ax, 0xf                                 
    1A0D  push ax                                     
    1A0E  mov ax, 4                                   
    1A11  push ax                                     
    1A12  mov ax, 0x1913                              
    1A15  push ax                                     
    1A16  mov ax, 0x18d6                              
    1A19  push ax                                     
    1A1A  mov ax, 1                                   
    1A1D  push ax                                     
    1A1E  call sub_0804                               
    1A21  mov sp, bp                                  
    1A23  xor ax, ax                                  
    1A25  push ax                                     
    1A26  push ax                                     
    1A27  mov ax, 0xf                                 
    1A2A  push ax                                     
    1A2B  mov ax, 4                                   
    1A2E  push ax                                     
    1A2F  mov ax, 0x1913                              
    1A32  push ax                                     
    1A33  mov ax, 0x18d6                              
    1A36  push ax                                     
    1A37  mov ax, 2                                   
    1A3A  push ax                                     
    1A3B  call sub_0804                               
    1A3E  mov sp, bp                                  
    1A40  xor ax, ax                                  
    1A42  push ax                                     
    1A43  push ax                                     
    1A44  mov ax, 0xf                                 
    1A47  push ax                                     
    1A48  mov ax, 4                                   
    1A4B  push ax                                     
    1A4C  mov ax, 0x1913                              
    1A4F  push ax                                     
    1A50  mov ax, 0x18d6                              
    1A53  push ax                                     
    1A54  mov ax, 3                                   
    1A57  push ax                                     
    1A58  call sub_0804                               
    1A5B  mov sp, bp                                  
    1A5D  xor ax, ax                                  
    1A5F  push ax                                     
    1A60  push ax                                     
    1A61  mov ax, 0xf                                 
    1A64  push ax                                     
    1A65  mov ax, 4                                   
    1A68  push ax                                     
    1A69  mov ax, 0x1913                              
    1A6C  push ax                                     
    1A6D  mov ax, 0x18d6                              
    1A70  push ax                                     
    1A71  mov ax, 4                                   
    1A74  push ax                                     
    1A75  call sub_0804                               
    1A78  mov sp, bp                                  
    1A7A  xor ax, ax                                  
    1A7C  push ax                                     
    1A7D  push ax                                     
    1A7E  mov ax, 0xf                                 
    1A81  push ax                                     
    1A82  mov ax, 4                                   
    1A85  push ax                                     
    1A86  mov ax, 0x1913                              
    1A89  push ax                                     
    1A8A  mov ax, 0x18d6                              
    1A8D  push ax                                     
    1A8E  mov ax, 5                                   
    1A91  push ax                                     
    1A92  call sub_0804                               
    1A95  mov sp, bp                                  
    1A97  xor ax, ax                                  
    1A99  push ax                                     
    1A9A  push ax                                     
    1A9B  mov ax, 0xf                                 
    1A9E  push ax                                     
    1A9F  mov ax, 4                                   
    1AA2  push ax                                     
    1AA3  mov ax, 0x1913                              
    1AA6  push ax                                     
    1AA7  mov ax, 0x18d6                              
    1AAA  push ax                                     
    1AAB  mov ax, 6                                   
    1AAE  push ax                                     
    1AAF  call sub_0804                               
    1AB2  mov sp, bp                                  
    1AB4  xor ax, ax                                  
    1AB6  push ax                                     
    1AB7  push ax                                     
    1AB8  mov ax, 0xf                                 
    1ABB  push ax                                     
    1ABC  mov ax, 4                                   
    1ABF  push ax                                     
    1AC0  mov ax, 0x1913                              
    1AC3  push ax                                     
    1AC4  mov ax, 0x18d6                              
    1AC7  push ax                                     
    1AC8  mov ax, 7                                   
    1ACB  push ax                                     
    1ACC  call sub_0804                               
    1ACF  mov sp, bp                                  
    1AD1  xor ax, ax                                  
    1AD3  push ax                                     
    1AD4  push ax                                     
    1AD5  mov ax, 0xf                                 
    1AD8  push ax                                     
    1AD9  mov ax, 4                                   
    1ADC  push ax                                     
    1ADD  mov ax, 0x1e0d                              
    1AE0  push ax                                     
    1AE1  mov ax, 0x1dd0                              
    1AE4  push ax                                     
    1AE5  mov ax, 8                                   
    1AE8  push ax                                     
    1AE9  call sub_0804                               
    1AEC  mov sp, bp                                  
    1AEE  xor ax, ax                                  
    1AF0  push ax                                     
    1AF1  push ax                                     
    1AF2  mov ax, 0xf                                 
    1AF5  push ax                                     
    1AF6  mov ax, 4                                   
    1AF9  push ax                                     
    1AFA  mov ax, 0x1e0d                              
    1AFD  push ax                                     
    1AFE  mov ax, 0x1dd0                              
    1B01  push ax                                     
    1B02  mov ax, 9                                   
    1B05  push ax                                     
    1B06  call sub_0804                               
    1B09  mov sp, bp                                  
    1B0B  xor ax, ax                                  
    1B0D  push ax                                     
    1B0E  push ax                                     
    1B0F  mov ax, 0xf                                 
    1B12  push ax                                     
    1B13  mov ax, 4                                   
    1B16  push ax                                     
    1B17  mov ax, 0x1e0d                              
    1B1A  push ax                                     
    1B1B  mov ax, 0x1dd0                              
    1B1E  push ax                                     
    1B1F  mov ax, 0xa                                 
    1B22  push ax                                     
    1B23  call sub_0804                               
    1B26  mov sp, bp                                  
    1B28  xor ax, ax                                  
    1B2A  push ax                                     
    1B2B  push ax                                     
    1B2C  mov ax, 0xf                                 
    1B2F  push ax                                     
    1B30  mov ax, 4                                   
    1B33  push ax                                     
    1B34  mov ax, 0x1e0d                              
    1B37  push ax                                     
    1B38  mov ax, 0x1dd0                              
    1B3B  push ax                                     
    1B3C  mov ax, 0xb                                 
    1B3F  push ax                                     
    1B40  call sub_0804                               
    1B43  mov sp, bp                                  
    1B45  xor ax, ax                                  
    1B47  push ax                                     
    1B48  push ax                                     
    1B49  mov ax, 0xf                                 
    1B4C  push ax                                     
    1B4D  mov ax, 4                                   
    1B50  push ax                                     
    1B51  mov ax, 0x1e0d                              
    1B54  push ax                                     
    1B55  mov ax, 0x1dd0                              
    1B58  push ax                                     
    1B59  mov ax, 0xc                                 
    1B5C  push ax                                     
    1B5D  call sub_0804                               
    1B60  mov sp, bp                                  
    1B62  xor ax, ax                                  
    1B64  push ax                                     
    1B65  push ax                                     
    1B66  mov ax, 0xf                                 
    1B69  push ax                                     
    1B6A  mov ax, 4                                   
    1B6D  push ax                                     
    1B6E  mov ax, 0x1e0d                              
    1B71  push ax                                     
    1B72  mov ax, 0x1dd0                              
    1B75  push ax                                     
    1B76  mov ax, 0xd                                 
    1B79  push ax                                     
    1B7A  call sub_0804                               
    1B7D  mov sp, bp                                  
    1B7F  call sub_2167                               
    1B82  pop bp                                      
    1B83  ret                                         

;----------------------------------------------------------------------------
sub_1B84:
    1B84  push bp                                     
    1B85  sub sp, 8                                   
    1B88  mov bp, sp                                  
    1B8A  mov ax, word ptr [bp + 0xc]                 
    1B8D  shl ax, 1                                   
    1B8F  mov si, ax                                  
    1B91  mov bx, word ptr [si + 0x16d8]              
    1B95  add word ptr [si + 0x16cc], bx              
    1B99  cmp word ptr [si + 0x16cc], 2               
    1B9E  mov word ptr [bp], ax                       
    1BA1  je L_1BAA                                   
    1BA3  cmp word ptr [si + 0x16cc], 0               
    1BA8  jne L_1BBB                                  
L_1BAA:
    1BAA  mov ax, word ptr [bp + 0xc]                 
    1BAD  shl ax, 1                                   
    1BAF  mov si, ax                                  
    1BB1  mov ax, word ptr [si + 0x16d8]              
    1BB5  neg ax                                      
    1BB7  mov word ptr [si + 0x16d8], ax              
L_1BBB:
    1BBB  mov ax, word ptr [bp + 0xc]                 
    1BBE  shl ax, 1                                   
    1BC0  mov si, ax                                  
    1BC2  cmp word ptr [si + 0x16cc], 2               
    1BC7  mov word ptr [bp], ax                       
    1BCA  jle L_1BD2                                  
    1BCC  mov word ptr [si + 0x16cc], 2               
L_1BD2:
    1BD2  mov ax, word ptr [bp + 0xc]                 
    1BD5  shl ax, 1                                   
    1BD7  mov si, ax                                  
    1BD9  mov bx, word ptr [si + 0x16cc]              
    1BDD  test bx, bx                                 
    1BDF  mov word ptr [bp], ax                       
    1BE2  jns L_1BEA                                  
    1BE4  mov word ptr [si + 0x16cc], 0               
L_1BEA:
    1BEA  mov ax, word ptr [bp + 0xe]                 
    1BED  jmp L_1DC3                                  
L_1BF0:
    1BF0  mov ax, word ptr [bp + 0x10]                
    1BF3  jmp L_1D02                                  
L_1BF6:
    1BF6  mov ax, word ptr [bp + 0xc]                 
    1BF9  shl ax, 1                                   
    1BFB  mov si, ax                                  
    1BFD  mov ax, word ptr [si + 0x16cc]              
    1C01  jmp L_1C6C                                  
L_1C03:
    1C03  mov ax, word ptr [bp + 0xc]                 
    1C06  add ax, 8                                   
    1C09  xor bx, bx                                  
    1C0B  push bx                                     
    1C0C  push bx                                     
    1C0D  mov bx, 0xf                                 
    1C10  push bx                                     
    1C11  mov bx, 4                                   
    1C14  push bx                                     
    1C15  mov bx, 0x2031                              
    1C18  push bx                                     
    1C19  mov bx, 0x1ff4                              
    1C1C  push bx                                     
    1C1D  push ax                                     
    1C1E  call sub_0804                               
    1C21  mov sp, bp                                  
    1C23  jmp L_1D12                                  
L_1C26:
    1C26  mov ax, word ptr [bp + 0xc]                 
    1C29  add ax, 8                                   
    1C2C  xor bx, bx                                  
    1C2E  push bx                                     
    1C2F  push bx                                     
    1C30  mov bx, 0xf                                 
    1C33  push bx                                     
    1C34  mov bx, 4                                   
    1C37  push bx                                     
    1C38  mov bx, 0x20e7                              
    1C3B  push bx                                     
    1C3C  mov bx, 0x20aa                              
    1C3F  push bx                                     
    1C40  push ax                                     
    1C41  call sub_0804                               
    1C44  mov sp, bp                                  
    1C46  jmp L_1D12                                  
L_1C49:
    1C49  mov ax, word ptr [bp + 0xc]                 
    1C4C  add ax, 8                                   
    1C4F  xor bx, bx                                  
    1C51  push bx                                     
    1C52  push bx                                     
    1C53  mov bx, 0xf                                 
    1C56  push bx                                     
    1C57  mov bx, 4                                   
    1C5A  push bx                                     
    1C5B  mov bx, 0x219d                              
    1C5E  push bx                                     
    1C5F  mov bx, 0x2160                              
    1C62  push bx                                     
    1C63  push ax                                     
    1C64  call sub_0804                               
    1C67  mov sp, bp                                  
    1C69  jmp L_1D12                                  
L_1C6C:
    1C6C  cmp ax, 2                                   
    1C6F  je L_1C49                                   
    1C71  cmp ax, 1                                   
    1C74  je L_1C26                                   
    1C76  cmp ax, 0                                   
    1C79  je L_1C03                                   
    1C7B  jmp L_1D12                                  
L_1C7E:
    1C7E  mov ax, word ptr [bp + 0xc]                 
    1C81  shl ax, 1                                   
    1C83  mov si, ax                                  
    1C85  mov ax, word ptr [si + 0x16cc]              
    1C89  jmp L_1CF1                                  
L_1C8B:
    1C8B  mov ax, word ptr [bp + 0xc]                 
    1C8E  add ax, 8                                   
    1C91  xor bx, bx                                  
    1C93  push bx                                     
    1C94  push bx                                     
    1C95  mov bx, 0xf                                 
    1C98  push bx                                     
    1C99  mov bx, 4                                   
    1C9C  push bx                                     
    1C9D  mov bx, 0x2309                              
    1CA0  push bx                                     
    1CA1  mov bx, 0x22cc                              
    1CA4  push bx                                     
    1CA5  push ax                                     
    1CA6  call sub_0804                               
    1CA9  mov sp, bp                                  
    1CAB  jmp L_1D12                                  
L_1CAD:
    1CAD  mov ax, word ptr [bp + 0xc]                 
    1CB0  add ax, 8                                   
    1CB3  xor bx, bx                                  
    1CB5  push bx                                     
    1CB6  push bx                                     
    1CB7  mov bx, 0xf                                 
    1CBA  push bx                                     
    1CBB  mov bx, 4                                   
    1CBE  push bx                                     
    1CBF  mov bx, 0x23bf                              
    1CC2  push bx                                     
    1CC3  mov bx, 0x2382                              
    1CC6  push bx                                     
    1CC7  push ax                                     
    1CC8  call sub_0804                               
    1CCB  mov sp, bp                                  
    1CCD  jmp L_1D12                                  
L_1CCF:
    1CCF  mov ax, word ptr [bp + 0xc]                 
    1CD2  add ax, 8                                   
    1CD5  xor bx, bx                                  
    1CD7  push bx                                     
    1CD8  push bx                                     
    1CD9  mov bx, 0xf                                 
    1CDC  push bx                                     
    1CDD  mov bx, 4                                   
    1CE0  push bx                                     
    1CE1  mov bx, 0x2475                              
    1CE4  push bx                                     
    1CE5  mov bx, 0x2438                              
    1CE8  push bx                                     
    1CE9  push ax                                     
    1CEA  call sub_0804                               
    1CED  mov sp, bp                                  
    1CEF  jmp L_1D12                                  
L_1CF1:
    1CF1  cmp ax, 2                                   
    1CF4  je L_1CCF                                   
    1CF6  cmp ax, 1                                   
    1CF9  je L_1CAD                                   
    1CFB  cmp ax, 0                                   
    1CFE  je L_1C8B                                   
    1D00  jmp L_1D12                                  
L_1D02:
    1D02  cmp ax, 4                                   
    1D05  jne L_1D0A                                  
    1D07  jmp L_1C7E                                  
L_1D0A:
    1D0A  cmp ax, 0                                   
    1D0D  jne L_1D12                                  
    1D0F  jmp L_1BF6                                  
L_1D12:
    1D12  mov ax, word ptr [bp + 0xc]                 
    1D15  add ax, 8                                   
    1D18  push word ptr [bp + 0x14]                   
    1D1B  push word ptr [bp + 0x12]                   
    1D1E  push ax                                     
    1D1F  call sub_07E4                               
    1D22  mov sp, bp                                  
    1D24  mov word ptr [bp + 6], ax                   
    1D27  jmp L_1DD3                                  
L_1D2A:
    1D2A  mov ax, word ptr [bp + 0xc]                 
    1D2D  shl ax, 1                                   
    1D2F  mov si, ax                                  
    1D31  mov ax, word ptr [si + 0x16cc]              
    1D35  jmp L_1D9D                                  
L_1D37:
    1D37  mov ax, word ptr [bp + 0xc]                 
    1D3A  add ax, 8                                   
    1D3D  xor bx, bx                                  
    1D3F  push bx                                     
    1D40  push bx                                     
    1D41  mov bx, 0xf                                 
    1D44  push bx                                     
    1D45  mov bx, 4                                   
    1D48  push bx                                     
    1D49  mov bx, 0x1e0d                              
    1D4C  push bx                                     
    1D4D  mov bx, 0x1dd0                              
    1D50  push bx                                     
    1D51  push ax                                     
    1D52  call sub_0804                               
    1D55  mov sp, bp                                  
    1D57  jmp L_1DAC                                  
L_1D59:
    1D59  mov ax, word ptr [bp + 0xc]                 
    1D5C  add ax, 8                                   
    1D5F  xor bx, bx                                  
    1D61  push bx                                     
    1D62  push bx                                     
    1D63  mov bx, 0xf                                 
    1D66  push bx                                     
    1D67  mov bx, 4                                   
    1D6A  push bx                                     
    1D6B  mov bx, 0x1e87                              
    1D6E  push bx                                     
    1D6F  mov bx, 0x1e4a                              
    1D72  push bx                                     
    1D73  push ax                                     
    1D74  call sub_0804                               
    1D77  mov sp, bp                                  
    1D79  jmp L_1DAC                                  
L_1D7B:
    1D7B  mov ax, word ptr [bp + 0xc]                 
    1D7E  add ax, 8                                   
    1D81  xor bx, bx                                  
    1D83  push bx                                     
    1D84  push bx                                     
    1D85  mov bx, 0xf                                 
    1D88  push bx                                     
    1D89  mov bx, 4                                   
    1D8C  push bx                                     
    1D8D  mov bx, 0x1f01                              
    1D90  push bx                                     
    1D91  mov bx, 0x1ec4                              
    1D94  push bx                                     
    1D95  push ax                                     
    1D96  call sub_0804                               
    1D99  mov sp, bp                                  
    1D9B  jmp L_1DAC                                  
L_1D9D:
    1D9D  cmp ax, 2                                   
    1DA0  je L_1D7B                                   
    1DA2  cmp ax, 1                                   
    1DA5  je L_1D59                                   
    1DA7  cmp ax, 0                                   
    1DAA  je L_1D37                                   
L_1DAC:
    1DAC  mov ax, word ptr [bp + 0xc]                 
    1DAF  add ax, 8                                   
    1DB2  push word ptr [bp + 0x14]                   
    1DB5  push word ptr [bp + 0x12]                   
    1DB8  push ax                                     
    1DB9  call sub_07E4                               
    1DBC  mov sp, bp                                  
    1DBE  mov word ptr [bp + 6], ax                   
    1DC1  jmp L_1DD3                                  
L_1DC3:
    1DC3  cmp ax, 1                                   
    1DC6  jne L_1DCB                                  
    1DC8  jmp L_1D2A                                  
L_1DCB:
    1DCB  cmp ax, 0                                   
    1DCE  jne L_1DD3                                  
    1DD0  jmp L_1BF0                                  
L_1DD3:
    1DD3  mov ax, word ptr [bp + 6]                   
    1DD6  add sp, 8                                   
    1DD9  pop bp                                      
    1DDA  ret                                         

;----------------------------------------------------------------------------
sub_1DDB:
    1DDB  push bp                                     
    1DDC  sub sp, 6                                   
    1DDF  mov bp, sp                                  
    1DE1  mov ax, word ptr [bp + 0xc]                 
    1DE4  jmp L_1E88                                  
L_1DE7:
    1DE7  mov ax, word ptr [bp + 0xe]                 
    1DEA  jmp L_1E30                                  
L_1DEC:
    1DEC  mov ax, word ptr [bp + 0xa]                 
    1DEF  add ax, 8                                   
    1DF2  xor bx, bx                                  
    1DF4  push bx                                     
    1DF5  push bx                                     
    1DF6  mov bx, 0xf                                 
    1DF9  push bx                                     
    1DFA  mov bx, 4                                   
    1DFD  push bx                                     
    1DFE  mov bx, 0x2253                              
    1E01  push bx                                     
    1E02  mov bx, 0x2216                              
    1E05  push bx                                     
    1E06  push ax                                     
    1E07  call sub_0804                               
    1E0A  mov sp, bp                                  
    1E0C  jmp L_1E3A                                  
L_1E0E:
    1E0E  mov ax, word ptr [bp + 0xa]                 
    1E11  add ax, 8                                   
    1E14  xor bx, bx                                  
    1E16  push bx                                     
    1E17  push bx                                     
    1E18  mov bx, 0xe                                 
    1E1B  push bx                                     
    1E1C  mov bx, 4                                   
    1E1F  push bx                                     
    1E20  mov bx, 0x2527                              
    1E23  push bx                                     
    1E24  mov bx, 0x24ee                              
    1E27  push bx                                     
    1E28  push ax                                     
    1E29  call sub_0804                               
    1E2C  mov sp, bp                                  
    1E2E  jmp L_1E3A                                  
L_1E30:
    1E30  cmp ax, 4                                   
    1E33  je L_1E0E                                   
    1E35  cmp ax, 0                                   
    1E38  je L_1DEC                                   
L_1E3A:
    1E3A  mov ax, word ptr [bp + 0xa]                 
    1E3D  add ax, 8                                   
    1E40  push word ptr [bp + 0x12]                   
    1E43  push word ptr [bp + 0x10]                   
    1E46  push ax                                     
    1E47  call sub_07E4                               
    1E4A  mov sp, bp                                  
    1E4C  mov word ptr [bp + 4], ax                   
    1E4F  jmp L_1E95                                  
L_1E51:
    1E51  mov ax, word ptr [bp + 0xa]                 
    1E54  add ax, 8                                   
    1E57  xor bx, bx                                  
    1E59  push bx                                     
    1E5A  push bx                                     
    1E5B  mov bx, 0xf                                 
    1E5E  push bx                                     
    1E5F  mov bx, 4                                   
    1E62  push bx                                     
    1E63  mov bx, 0x1f7b                              
    1E66  push bx                                     
    1E67  mov bx, 0x1f3e                              
    1E6A  push bx                                     
    1E6B  push ax                                     
    1E6C  call sub_0804                               
    1E6F  mov sp, bp                                  
    1E71  mov ax, word ptr [bp + 0xa]                 
    1E74  add ax, 8                                   
    1E77  push word ptr [bp + 0x12]                   
    1E7A  push word ptr [bp + 0x10]                   
    1E7D  push ax                                     
    1E7E  call sub_07E4                               
    1E81  mov sp, bp                                  
    1E83  mov word ptr [bp + 4], ax                   
    1E86  jmp L_1E95                                  
L_1E88:
    1E88  cmp ax, 1                                   
    1E8B  je L_1E51                                   
    1E8D  cmp ax, 0                                   
    1E90  jne L_1E95                                  
    1E92  jmp L_1DE7                                  
L_1E95:
    1E95  mov ax, word ptr [bp + 4]                   
    1E98  add sp, 6                                   
    1E9B  pop bp                                      
    1E9C  ret                                         

;----------------------------------------------------------------------------
sub_1E9D:
    1E9D  push bp                                     
    1E9E  sub sp, 4                                   
    1EA1  mov bp, sp                                  
    1EA3  mov ax, word ptr [bp + 0xa]                 
    1EA6  jmp L_2004                                  
L_1EA9:
    1EA9  xor ax, ax                                  
    1EAB  push ax                                     
    1EAC  push ax                                     
    1EAD  mov ax, 0xf                                 
    1EB0  push ax                                     
    1EB1  mov ax, 4                                   
    1EB4  push ax                                     
    1EB5  mov ax, 0x1913                              
    1EB8  push ax                                     
    1EB9  mov ax, 0x18d6                              
    1EBC  push ax                                     
    1EBD  push word ptr [bp + 8]                      
    1EC0  call sub_0804                               
    1EC3  mov sp, bp                                  
    1EC5  push word ptr [bp + 0xe]                    
    1EC8  push word ptr [bp + 0xc]                    
    1ECB  push word ptr [bp + 8]                      
    1ECE  call sub_07E4                               
    1ED1  mov sp, bp                                  
    1ED3  mov word ptr [bp + 2], ax                   
    1ED6  jmp L_2012                                  
L_1ED9:
    1ED9  xor ax, ax                                  
    1EDB  push ax                                     
    1EDC  push ax                                     
    1EDD  mov ax, 0xf                                 
    1EE0  push ax                                     
    1EE1  mov ax, 4                                   
    1EE4  push ax                                     
    1EE5  mov ax, 0x19c9                              
    1EE8  push ax                                     
    1EE9  mov ax, 0x198c                              
    1EEC  push ax                                     
    1EED  push word ptr [bp + 8]                      
    1EF0  call sub_0804                               
    1EF3  mov sp, bp                                  
    1EF5  push word ptr [bp + 0xe]                    
    1EF8  push word ptr [bp + 0xc]                    
    1EFB  push word ptr [bp + 8]                      
    1EFE  call sub_07E4                               
    1F01  mov sp, bp                                  
    1F03  mov word ptr [bp + 2], ax                   
    1F06  jmp L_2012                                  
L_1F09:
    1F09  xor ax, ax                                  
    1F0B  push ax                                     
    1F0C  push ax                                     
    1F0D  mov ax, 0xf                                 
    1F10  push ax                                     
    1F11  mov ax, 4                                   
    1F14  push ax                                     
    1F15  mov ax, 0x1a43                              
    1F18  push ax                                     
    1F19  mov ax, 0x1a06                              
    1F1C  push ax                                     
    1F1D  push word ptr [bp + 8]                      
    1F20  call sub_0804                               
    1F23  mov sp, bp                                  
    1F25  push word ptr [bp + 0xe]                    
    1F28  push word ptr [bp + 0xc]                    
    1F2B  push word ptr [bp + 8]                      
    1F2E  call sub_07E4                               
    1F31  mov sp, bp                                  
    1F33  mov word ptr [bp + 2], ax                   
    1F36  jmp L_2012                                  
L_1F39:
    1F39  xor ax, ax                                  
    1F3B  push ax                                     
    1F3C  push ax                                     
    1F3D  mov ax, 0xf                                 
    1F40  push ax                                     
    1F41  mov ax, 4                                   
    1F44  push ax                                     
    1F45  mov ax, 0x1abd                              
    1F48  push ax                                     
    1F49  mov ax, 0x1a80                              
    1F4C  push ax                                     
    1F4D  push word ptr [bp + 8]                      
    1F50  call sub_0804                               
    1F53  mov sp, bp                                  
    1F55  push word ptr [bp + 0xe]                    
    1F58  push word ptr [bp + 0xc]                    
    1F5B  push word ptr [bp + 8]                      
    1F5E  call sub_07E4                               
    1F61  mov sp, bp                                  
    1F63  mov word ptr [bp + 2], ax                   
    1F66  jmp L_2012                                  
L_1F69:
    1F69  xor ax, ax                                  
    1F6B  push ax                                     
    1F6C  push ax                                     
    1F6D  mov ax, 0xf                                 
    1F70  push ax                                     
    1F71  mov ax, 4                                   
    1F74  push ax                                     
    1F75  mov ax, 0x1b37                              
    1F78  push ax                                     
    1F79  mov ax, 0x1afa                              
    1F7C  push ax                                     
    1F7D  push word ptr [bp + 8]                      
    1F80  call sub_0804                               
    1F83  mov sp, bp                                  
    1F85  push word ptr [bp + 0xe]                    
    1F88  push word ptr [bp + 0xc]                    
    1F8B  push word ptr [bp + 8]                      
    1F8E  call sub_07E4                               
    1F91  mov sp, bp                                  
    1F93  mov word ptr [bp + 2], ax                   
    1F96  jmp L_2012                                  
L_1F98:
    1F98  xor ax, ax                                  
    1F9A  push ax                                     
    1F9B  push ax                                     
    1F9C  mov ax, 0xf                                 
    1F9F  push ax                                     
    1FA0  mov ax, 4                                   
    1FA3  push ax                                     
    1FA4  mov ax, 0x1bb1                              
    1FA7  push ax                                     
    1FA8  mov ax, 0x1b74                              
    1FAB  push ax                                     
    1FAC  push word ptr [bp + 8]                      
    1FAF  call sub_0804                               
    1FB2  mov sp, bp                                  
    1FB4  push word ptr [bp + 0xe]                    
    1FB7  push word ptr [bp + 0xc]                    
    1FBA  push word ptr [bp + 8]                      
    1FBD  call sub_07E4                               
    1FC0  mov sp, bp                                  
    1FC2  mov word ptr [bp + 2], ax                   
    1FC5  jmp L_2012                                  
L_1FC7:
    1FC7  xor ax, ax                                  
    1FC9  push ax                                     
    1FCA  push ax                                     
    1FCB  mov ax, 0xf                                 
    1FCE  push ax                                     
    1FCF  mov ax, 4                                   
    1FD2  push ax                                     
    1FD3  mov ax, 0x1c2b                              
    1FD6  push ax                                     
    1FD7  mov ax, 0x1bee                              
    1FDA  push ax                                     
    1FDB  push word ptr [bp + 8]                      
    1FDE  call sub_0804                               
    1FE1  mov sp, bp                                  
    1FE3  push word ptr [bp + 0xe]                    
    1FE6  push word ptr [bp + 0xc]                    
    1FE9  push word ptr [bp + 8]                      
    1FEC  call sub_07E4                               
    1FEF  mov sp, bp                                  
    1FF1  mov word ptr [bp + 2], ax                   
    1FF4  jmp L_2012                                  
          ; jump table (switch at 200D, values 0..6, default L_2012)
          ;   case 0 -> L_1EA9
          ;   case 1 -> L_1ED9
          ;   case 2 -> L_1F09
          ;   case 3 -> L_1F39
          ;   case 4 -> L_1F69
          ;   case 5 -> L_1F98
          ;   case 6 -> L_1FC7
L_2004:
    2004  mov si, ax                                  
    2006  cmp si, 7                                   
    2009  jae L_2012                                  
    200B  shl si, 1                                   
    200D  jmp word ptr cs:[si + 0x1ff6]               
L_2012:
    2012  mov ax, word ptr [bp + 2]                   
    2015  add sp, 4                                   
    2018  pop bp                                      
    2019  ret                                         

;----------------------------------------------------------------------------
sub_201A:
    201A  push bp                                     
    201B  mov bp, sp                                  
    201D  mov ax, word ptr [bp + 4]                   
    2020  jmp L_2079                                  
L_2022:
    2022  mov ax, 0xc                                 
    2025  push ax                                     
    2026  mov ax, 4                                   
    2029  push ax                                     
    202A  mov ax, 0x17e1                              
    202D  push ax                                     
    202E  mov ax, 0x17b0                              
    2031  push ax                                     
    2032  push word ptr [bp + 8]                      
    2035  push word ptr [bp + 6]                      
    2038  call sub_08AD                               
    203B  mov sp, bp                                  
    203D  jmp L_2088                                  
L_203F:
    203F  mov ax, 0xc                                 
    2042  push ax                                     
    2043  mov ax, 4                                   
    2046  push ax                                     
    2047  mov ax, 0x1843                              
    204A  push ax                                     
    204B  mov ax, 0x1812                              
    204E  push ax                                     
    204F  push word ptr [bp + 8]                      
    2052  push word ptr [bp + 6]                      
    2055  call sub_08AD                               
    2058  mov sp, bp                                  
    205A  jmp L_2088                                  
L_205C:
    205C  mov ax, 0xc                                 
    205F  push ax                                     
    2060  mov ax, 4                                   
    2063  push ax                                     
    2064  mov ax, 0x18a5                              
    2067  push ax                                     
    2068  mov ax, 0x1874                              
    206B  push ax                                     
    206C  push word ptr [bp + 8]                      
    206F  push word ptr [bp + 6]                      
    2072  call sub_08AD                               
    2075  mov sp, bp                                  
    2077  jmp L_2088                                  
L_2079:
    2079  cmp ax, 2                                   
    207C  je L_205C                                   
    207E  cmp ax, 1                                   
    2081  je L_203F                                   
    2083  cmp ax, 0                                   
    2086  je L_2022                                   
L_2088:
    2088  pop bp                                      
    2089  ret                                         

;----------------------------------------------------------------------------
sub_208A:
    208A  push bp                                     
    208B  mov bp, sp                                  
    208D  mov ax, 0xa                                 
    2090  push ax                                     
    2091  mov ax, 4                                   
    2094  push ax                                     
    2095  push word ptr [bp + 6]                      
    2098  push word ptr [bp + 4]                      
    209B  call sub_084F                               
    209E  mov sp, bp                                  
    20A0  mov ax, 0xa                                 
    20A3  push ax                                     
    20A4  mov ax, 4                                   
    20A7  push ax                                     
    20A8  mov ax, 0x170d                              
    20AB  push ax                                     
    20AC  mov ax, 0x16e4                              
    20AF  push ax                                     
    20B0  push word ptr [bp + 6]                      
    20B3  push word ptr [bp + 4]                      
    20B6  call sub_08AD                               
    20B9  mov sp, bp                                  
    20BB  call sub_0876                               
    20BE  pop bp                                      
    20BF  ret                                         

;----------------------------------------------------------------------------
sub_20C0:
    20C0  push bp                                     
    20C1  mov bp, sp                                  
    20C3  mov ax, 0xa                                 
    20C6  push ax                                     
    20C7  mov ax, 4                                   
    20CA  push ax                                     
    20CB  push word ptr [bp + 6]                      
    20CE  push word ptr [bp + 4]                      
    20D1  call sub_084F                               
    20D4  mov sp, bp                                  
    20D6  mov ax, 0xa                                 
    20D9  push ax                                     
    20DA  mov ax, 4                                   
    20DD  push ax                                     
    20DE  mov ax, 0x1787                              
    20E1  push ax                                     
    20E2  mov ax, 0x175e                              
    20E5  push ax                                     
    20E6  push word ptr [bp + 6]                      
    20E9  push word ptr [bp + 4]                      
    20EC  call sub_08AD                               
    20EF  mov sp, bp                                  
    20F1  call sub_0876                               
    20F4  pop bp                                      
    20F5  ret                                         

;----------------------------------------------------------------------------
sub_20F6:
    20F6  push bp                                     
    20F7  mov bp, sp                                  
    20F9  xor ax, ax                                  
    20FB  mov word ptr [0x2702], 1                    
    2101  push ax                                     
    2102  push ax                                     
    2103  mov bx, 0xf                                 
    2106  push bx                                     
    2107  mov bx, 4                                   
    210A  push bx                                     
    210B  mov bx, 0x2c1c                              
    210E  push bx                                     
    210F  mov bx, 0x2bdf                              
    2112  push bx                                     
    2113  mov bx, 0x2ba2                              
    2116  push bx                                     
    2117  push ax                                     
    2118  mov word ptr [0x2700], ax                   
    211B  mov word ptr [0x2704], ax                   
    211E  call sub_0754                               
    2121  mov sp, bp                                  
    2123  xor ax, ax                                  
    2125  push ax                                     
    2126  push ax                                     
    2127  mov ax, 0xf                                 
    212A  push ax                                     
    212B  mov ax, 4                                   
    212E  push ax                                     
    212F  mov ax, 0x2b66                              
    2132  push ax                                     
    2133  mov ax, 0x2b29                              
    2136  push ax                                     
    2137  mov ax, 0x2aec                              
    213A  push ax                                     
    213B  mov ax, 0xe                                 
    213E  push ax                                     
    213F  call sub_0754                               
    2142  mov sp, bp                                  
    2144  xor ax, ax                                  
    2146  push ax                                     
    2147  push ax                                     
    2148  mov ax, 7                                   
    214B  push ax                                     
    214C  mov ax, 2                                   
    214F  push ax                                     
    2150  mov ax, 0x2a48                              
    2153  push ax                                     
    2154  mov ax, 0x2a39                              
    2157  push ax                                     
    2158  mov ax, 0x2a2a                              
    215B  push ax                                     
    215C  mov ax, 0xf                                 
    215F  push ax                                     
    2160  call sub_0754                               
    2163  mov sp, bp                                  
    2165  pop bp                                      
    2166  ret                                         

;----------------------------------------------------------------------------
sub_2167:
    2167  push bp                                     
    2168  mov bp, sp                                  
    216A  xor ax, ax                                  
    216C  mov word ptr [0x2702], 1                    
    2172  push ax                                     
    2173  push ax                                     
    2174  mov bx, 0xf                                 
    2177  push bx                                     
    2178  mov bx, 4                                   
    217B  push bx                                     
    217C  mov bx, 0x2bdf                              
    217F  push bx                                     
    2180  mov bx, 0x2ba2                              
    2183  push bx                                     
    2184  push ax                                     
    2185  mov word ptr [0x2700], ax                   
    2188  mov word ptr [0x2704], ax                   
    218B  call sub_0804                               
    218E  mov sp, bp                                  
    2190  xor ax, ax                                  
    2192  push ax                                     
    2193  push ax                                     
    2194  mov ax, 0xf                                 
    2197  push ax                                     
    2198  mov ax, 4                                   
    219B  push ax                                     
    219C  mov ax, 0x2b29                              
    219F  push ax                                     
    21A0  mov ax, 0x2aec                              
    21A3  push ax                                     
    21A4  mov ax, 0xe                                 
    21A7  push ax                                     
    21A8  call sub_0804                               
    21AB  mov sp, bp                                  
    21AD  xor ax, ax                                  
    21AF  push ax                                     
    21B0  push ax                                     
    21B1  mov ax, 7                                   
    21B4  push ax                                     
    21B5  mov ax, 2                                   
    21B8  push ax                                     
    21B9  mov ax, 0x2a39                              
    21BC  push ax                                     
    21BD  mov ax, 0x2a2a                              
    21C0  push ax                                     
    21C1  mov ax, 0xf                                 
    21C4  push ax                                     
    21C5  call sub_0804                               
    21C8  mov sp, bp                                  
    21CA  pop bp                                      
    21CB  ret                                         

;----------------------------------------------------------------------------
sub_21CC:
    21CC  push bp                                     
    21CD  sub sp, 4                                   
    21D0  mov bp, sp                                  
    21D2  mov ax, word ptr [bp + 8]                   
    21D5  add ax, 0x10                                
    21D8  mov bx, word ptr [bp + 0xa]                 
    21DB  dec bx                                      
    21DC  mov cx, 0x12                                
    21DF  push cx                                     
    21E0  mov cx, 2                                   
    21E3  push cx                                     
    21E4  push bx                                     
    21E5  push ax                                     
    21E6  call sub_084F                               
    21E9  mov sp, bp                                  
    21EB  mov ax, word ptr [bp + 8]                   
    21EE  add ax, 0x10                                
    21F1  mov bx, word ptr [bp + 0xa]                 
    21F4  dec bx                                      
    21F5  mov cx, 0x12                                
    21F8  push cx                                     
    21F9  mov cx, 2                                   
    21FC  push cx                                     
    21FD  mov cx, 0x272b                              
    2200  push cx                                     
    2201  mov cx, 0x2706                              
    2204  push cx                                     
    2205  push bx                                     
    2206  push ax                                     
    2207  call sub_08AD                               
    220A  mov sp, bp                                  
    220C  call sub_0876                               
    220F  add sp, 4                                   
    2212  pop bp                                      
    2213  ret                                         

;----------------------------------------------------------------------------
sub_2214:
    2214  push bp                                     
    2215  sub sp, 4                                   
    2218  mov bp, sp                                  
    221A  mov ax, word ptr [bp + 8]                   
    221D  sub ax, 8                                   
    2220  mov bx, word ptr [bp + 0xa]                 
    2223  dec bx                                      
    2224  mov cx, 0x12                                
    2227  push cx                                     
    2228  mov cx, 2                                   
    222B  push cx                                     
    222C  push bx                                     
    222D  push ax                                     
    222E  call sub_084F                               
    2231  mov sp, bp                                  
    2233  mov ax, word ptr [bp + 8]                   
    2236  sub ax, 8                                   
    2239  mov bx, word ptr [bp + 0xa]                 
    223C  dec bx                                      
    223D  mov cx, 0x12                                
    2240  push cx                                     
    2241  mov cx, 2                                   
    2244  push cx                                     
    2245  mov cx, 0x2775                              
    2248  push cx                                     
    2249  mov cx, 0x2750                              
    224C  push cx                                     
    224D  push bx                                     
    224E  push ax                                     
    224F  call sub_08AD                               
    2252  mov sp, bp                                  
    2254  call sub_0876                               
    2257  add sp, 4                                   
    225A  pop bp                                      
    225B  ret                                         

;----------------------------------------------------------------------------
sub_225C:
    225C  push bp                                     
    225D  sub sp, 4                                   
    2260  mov bp, sp                                  
    2262  mov ax, word ptr [bp + 8]                   
    2265  sub ax, 4                                   
    2268  mov bx, word ptr [bp + 0xa]                 
    226B  sub bx, 6                                   
    226E  mov cx, 6                                   
    2271  push cx                                     
    2272  push cx                                     
    2273  push bx                                     
    2274  push ax                                     
    2275  call sub_084F                               
    2278  mov sp, bp                                  
    227A  mov ax, word ptr [bp + 8]                   
    227D  sub ax, 4                                   
    2280  mov bx, word ptr [bp + 0xa]                 
    2283  sub bx, 6                                   
    2286  mov cx, 6                                   
    2289  push cx                                     
    228A  push cx                                     
    228B  mov cx, 0x27bf                              
    228E  push cx                                     
    228F  mov cx, 0x279a                              
    2292  push cx                                     
    2293  push bx                                     
    2294  push ax                                     
    2295  call sub_08AD                               
    2298  mov sp, bp                                  
    229A  call sub_0876                               
    229D  add sp, 4                                   
    22A0  pop bp                                      
    22A1  ret                                         

;----------------------------------------------------------------------------
sub_22A2:
    22A2  push bp                                     
    22A3  sub sp, 4                                   
    22A6  mov bp, sp                                  
    22A8  mov ax, word ptr [bp + 8]                   
    22AB  sub ax, 4                                   
    22AE  mov bx, word ptr [bp + 0xa]                 
    22B1  add bx, 0xf                                 
    22B4  mov cx, 6                                   
    22B7  push cx                                     
    22B8  push cx                                     
    22B9  push bx                                     
    22BA  push ax                                     
    22BB  call sub_084F                               
    22BE  mov sp, bp                                  
    22C0  mov ax, word ptr [bp + 8]                   
    22C3  sub ax, 4                                   
    22C6  mov bx, word ptr [bp + 0xa]                 
    22C9  add bx, 0xf                                 
    22CC  mov cx, 6                                   
    22CF  push cx                                     
    22D0  push cx                                     
    22D1  mov cx, 0x2809                              
    22D4  push cx                                     
    22D5  mov cx, 0x27e4                              
    22D8  push cx                                     
    22D9  push bx                                     
    22DA  push ax                                     
    22DB  call sub_08AD                               
    22DE  mov sp, bp                                  
    22E0  call sub_0876                               
    22E3  add sp, 4                                   
    22E6  pop bp                                      
    22E7  ret                                         

;----------------------------------------------------------------------------
sub_22E8:
    22E8  push bp                                     
    22E9  sub sp, 4                                   
    22EC  mov bp, sp                                  
    22EE  mov ax, word ptr [bp + 8]                   
    22F1  sub ax, 4                                   
    22F4  mov bx, word ptr [bp + 0xa]                 
    22F7  add bx, 0xf                                 
    22FA  mov cx, 8                                   
    22FD  push cx                                     
    22FE  mov cx, 6                                   
    2301  push cx                                     
    2302  push bx                                     
    2303  push ax                                     
    2304  call sub_084F                               
    2307  mov sp, bp                                  
    2309  mov ax, word ptr [bp + 8]                   
    230C  sub ax, 4                                   
    230F  mov bx, word ptr [bp + 0xa]                 
    2312  add bx, 0xf                                 
    2315  mov cx, 8                                   
    2318  push cx                                     
    2319  mov cx, 6                                   
    231C  push cx                                     
    231D  mov cx, 0x285f                              
    2320  push cx                                     
    2321  mov cx, 0x282e                              
    2324  push cx                                     
    2325  push bx                                     
    2326  push ax                                     
    2327  call sub_08AD                               
    232A  mov sp, bp                                  
    232C  call sub_0876                               
    232F  add sp, 4                                   
    2332  pop bp                                      
    2333  ret                                         

;----------------------------------------------------------------------------
sub_2334:
    2334  push bp                                     
    2335  sub sp, 4                                   
    2338  mov bp, sp                                  
    233A  mov ax, word ptr [bp + 8]                   
    233D  sub ax, 4                                   
    2340  mov bx, word ptr [bp + 0xa]                 
    2343  add bx, 0x11                                
    2346  mov cx, 6                                   
    2349  push cx                                     
    234A  push cx                                     
    234B  push bx                                     
    234C  push ax                                     
    234D  call sub_084F                               
    2350  mov sp, bp                                  
    2352  mov ax, word ptr [bp + 8]                   
    2355  sub ax, 4                                   
    2358  mov bx, word ptr [bp + 0xa]                 
    235B  add bx, 0x11                                
    235E  mov cx, 6                                   
    2361  push cx                                     
    2362  push cx                                     
    2363  mov cx, 0x28b5                              
    2366  push cx                                     
    2367  mov cx, 0x2890                              
    236A  push cx                                     
    236B  push bx                                     
    236C  push ax                                     
    236D  call sub_08AD                               
    2370  mov sp, bp                                  
    2372  call sub_0876                               
    2375  add sp, 4                                   
    2378  pop bp                                      
    2379  ret                                         

;----------------------------------------------------------------------------
sub_237A:
    237A  push bp                                     
    237B  sub sp, 6                                   
    237E  mov bp, sp                                  
    2380  mov word ptr [bp + 4], 0xe                  
L_2385:
    2385  cmp word ptr [bp + 4], 0xc8                 
    238A  jl L_238F                                   
    238C  jmp L_24C1                                  
L_238F:
    238F  mov word ptr [bp + 2], 0                    
L_2394:
    2394  cmp word ptr [bp + 2], 0x140                
    2399  jl L_239E                                   
    239B  jmp L_24BA                                  
L_239E:
    239E  mov ax, word ptr [bp + 0xa]                 
    23A1  jmp L_24A0                                  
L_23A4:
    23A4  mov ax, 4                                   
    23A7  push ax                                     
    23A8  mov ax, 5                                   
    23AB  push ax                                     
    23AC  mov ax, 0x28ef                              
    23AF  push ax                                     
    23B0  mov ax, 0x28da                              
    23B3  push ax                                     
    23B4  push word ptr [bp + 4]                      
    23B7  push word ptr [bp + 2]                      
    23BA  call sub_08AD                               
    23BD  mov sp, bp                                  
    23BF  jmp L_24B3                                  
L_23C2:
    23C2  mov ax, 4                                   
    23C5  push ax                                     
    23C6  mov ax, 5                                   
    23C9  push ax                                     
    23CA  mov ax, 0x2919                              
    23CD  push ax                                     
    23CE  mov ax, 0x2904                              
    23D1  push ax                                     
    23D2  push word ptr [bp + 4]                      
    23D5  push word ptr [bp + 2]                      
    23D8  call sub_08AD                               
    23DB  mov sp, bp                                  
    23DD  jmp L_24B3                                  
L_23E0:
    23E0  mov ax, 4                                   
    23E3  push ax                                     
    23E4  mov ax, 5                                   
    23E7  push ax                                     
    23E8  mov ax, 0x2943                              
    23EB  push ax                                     
    23EC  mov ax, 0x292e                              
    23EF  push ax                                     
    23F0  push word ptr [bp + 4]                      
    23F3  push word ptr [bp + 2]                      
    23F6  call sub_08AD                               
    23F9  mov sp, bp                                  
    23FB  jmp L_24B3                                  
L_23FE:
    23FE  mov ax, 4                                   
    2401  push ax                                     
    2402  mov ax, 5                                   
    2405  push ax                                     
    2406  mov ax, 0x296d                              
    2409  push ax                                     
    240A  mov ax, 0x2958                              
    240D  push ax                                     
    240E  push word ptr [bp + 4]                      
    2411  push word ptr [bp + 2]                      
    2414  call sub_08AD                               
    2417  mov sp, bp                                  
    2419  jmp L_24B3                                  
L_241C:
    241C  mov ax, 4                                   
    241F  push ax                                     
    2420  mov ax, 5                                   
    2423  push ax                                     
    2424  mov ax, 0x2997                              
    2427  push ax                                     
    2428  mov ax, 0x2982                              
    242B  push ax                                     
    242C  push word ptr [bp + 4]                      
    242F  push word ptr [bp + 2]                      
    2432  call sub_08AD                               
    2435  mov sp, bp                                  
    2437  jmp L_24B3                                  
L_2439:
    2439  mov ax, 4                                   
    243C  push ax                                     
    243D  mov ax, 5                                   
    2440  push ax                                     
    2441  mov ax, 0x29c1                              
    2444  push ax                                     
    2445  mov ax, 0x29ac                              
    2448  push ax                                     
    2449  push word ptr [bp + 4]                      
    244C  push word ptr [bp + 2]                      
    244F  call sub_08AD                               
    2452  mov sp, bp                                  
    2454  jmp L_24B3                                  
L_2456:
    2456  mov ax, 4                                   
    2459  push ax                                     
    245A  mov ax, 5                                   
    245D  push ax                                     
    245E  mov ax, 0x29eb                              
    2461  push ax                                     
    2462  mov ax, 0x29d6                              
    2465  push ax                                     
    2466  push word ptr [bp + 4]                      
    2469  push word ptr [bp + 2]                      
    246C  call sub_08AD                               
    246F  mov sp, bp                                  
    2471  jmp L_24B3                                  
L_2473:
    2473  mov ax, 4                                   
    2476  push ax                                     
    2477  mov ax, 5                                   
    247A  push ax                                     
    247B  mov ax, 0x2a15                              
    247E  push ax                                     
    247F  mov ax, 0x2a00                              
    2482  push ax                                     
    2483  push word ptr [bp + 4]                      
    2486  push word ptr [bp + 2]                      
    2489  call sub_08AD                               
    248C  mov sp, bp                                  
    248E  jmp L_24B3                                  
          ; jump table (switch at 24AE, values 1..8, default L_24B3)
          ;   case 1 -> L_23A4
          ;   case 2 -> L_23C2
          ;   case 3 -> L_23E0
          ;   case 4 -> L_23FE
          ;   case 5 -> L_241C
          ;   case 6 -> L_2439
          ;   case 7 -> L_2456
          ;   case 8 -> L_2473
L_24A0:
    24A0  mov si, ax                                  
    24A2  sub si, 1                                   
    24A5  jb L_24B3                                   
    24A7  cmp si, 8                                   
    24AA  jae L_24B3                                  
    24AC  shl si, 1                                   
    24AE  jmp word ptr cs:[si + 0x2490]               
L_24B3:
    24B3  add word ptr [bp + 2], 0x14                 
    24B7  jmp L_2394                                  
L_24BA:
    24BA  add word ptr [bp + 4], 4                    
    24BE  jmp L_2385                                  
L_24C1:
    24C1  add sp, 6                                   
    24C4  pop bp                                      
    24C5  ret                                         

;----------------------------------------------------------------------------
sub_24C6:
    24C6  push bp                                     
    24C7  sub sp, 2                                   
    24CA  mov bp, sp                                  
    24CC  mov ax, word ptr [bp + 0xa]                 
    24CF  jmp L_25FB                                  
L_24D2:
    24D2  mov ax, word ptr [0x2704]                   
    24D5  inc ax                                      
    24D6  cmp ax, 2                                   
    24D9  mov word ptr [0x2704], ax                   
    24DC  jle L_24E4                                  
    24DE  mov word ptr [0x2704], 0                    
L_24E4:
    24E4  mov ax, word ptr [0x2704]                   
    24E7  jmp L_2546                                  
L_24E9:
    24E9  xor ax, ax                                  
    24EB  push ax                                     
    24EC  push ax                                     
    24ED  mov ax, 7                                   
    24F0  push ax                                     
    24F1  mov ax, 2                                   
    24F4  push ax                                     
    24F5  mov ax, 0x2a39                              
    24F8  push ax                                     
    24F9  mov ax, 0x2a2a                              
    24FC  push ax                                     
    24FD  mov ax, 0xf                                 
    2500  push ax                                     
    2501  call sub_0804                               
    2504  mov sp, bp                                  
    2506  jmp L_2555                                  
L_2508:
    2508  xor ax, ax                                  
    250A  push ax                                     
    250B  push ax                                     
    250C  mov ax, 7                                   
    250F  push ax                                     
    2510  mov ax, 2                                   
    2513  push ax                                     
    2514  mov ax, 0x2a65                              
    2517  push ax                                     
    2518  mov ax, 0x2a56                              
    251B  push ax                                     
    251C  mov ax, 0xf                                 
    251F  push ax                                     
    2520  call sub_0804                               
    2523  mov sp, bp                                  
    2525  jmp L_2555                                  
L_2527:
    2527  xor ax, ax                                  
    2529  push ax                                     
    252A  push ax                                     
    252B  mov ax, 7                                   
    252E  push ax                                     
    252F  mov ax, 2                                   
    2532  push ax                                     
    2533  mov ax, 0x2a83                              
    2536  push ax                                     
    2537  mov ax, 0x2a74                              
    253A  push ax                                     
    253B  mov ax, 0xf                                 
    253E  push ax                                     
    253F  call sub_0804                               
    2542  mov sp, bp                                  
    2544  jmp L_2555                                  
L_2546:
    2546  cmp ax, 2                                   
    2549  je L_2527                                   
    254B  cmp ax, 1                                   
    254E  je L_2508                                   
    2550  cmp ax, 0                                   
    2553  je L_24E9                                   
L_2555:
    2555  push word ptr [bp + 8]                      
    2558  push word ptr [bp + 6]                      
    255B  mov ax, 0xf                                 
    255E  push ax                                     
    255F  call sub_07E4                               
    2562  mov sp, bp                                  
    2564  add sp, 2                                   
    2567  pop bp                                      
    2568  ret                                         
L_2569:
    2569  xor ax, ax                                  
    256B  push ax                                     
    256C  push ax                                     
    256D  mov ax, 7                                   
    2570  push ax                                     
    2571  mov ax, 2                                   
    2574  push ax                                     
    2575  mov ax, 0x2aa1                              
    2578  push ax                                     
    2579  mov ax, 0x2a92                              
    257C  push ax                                     
    257D  mov ax, 0xf                                 
    2580  push ax                                     
    2581  call sub_0804                               
    2584  mov sp, bp                                  
    2586  push word ptr [bp + 8]                      
    2589  push word ptr [bp + 6]                      
    258C  mov ax, 0xf                                 
    258F  push ax                                     
    2590  call sub_07E4                               
    2593  mov sp, bp                                  
    2595  jmp L_2609                                  
L_2597:
    2597  xor ax, ax                                  
    2599  push ax                                     
    259A  push ax                                     
    259B  mov ax, 7                                   
    259E  push ax                                     
    259F  mov ax, 2                                   
    25A2  push ax                                     
    25A3  mov ax, 0x2abf                              
    25A6  push ax                                     
    25A7  mov ax, 0x2ab0                              
    25AA  push ax                                     
    25AB  mov ax, 0xf                                 
    25AE  push ax                                     
    25AF  call sub_0804                               
    25B2  mov sp, bp                                  
    25B4  push word ptr [bp + 8]                      
    25B7  push word ptr [bp + 6]                      
    25BA  mov ax, 0xf                                 
    25BD  push ax                                     
    25BE  call sub_07E4                               
    25C1  mov sp, bp                                  
    25C3  jmp L_2609                                  
L_25C5:
    25C5  xor ax, ax                                  
    25C7  push ax                                     
    25C8  push ax                                     
    25C9  mov ax, 7                                   
    25CC  push ax                                     
    25CD  mov ax, 2                                   
    25D0  push ax                                     
    25D1  mov ax, 0x2add                              
    25D4  push ax                                     
    25D5  mov ax, 0x2ace                              
    25D8  push ax                                     
    25D9  mov ax, 0xf                                 
    25DC  push ax                                     
    25DD  call sub_0804                               
    25E0  mov sp, bp                                  
    25E2  push word ptr [bp + 8]                      
    25E5  push word ptr [bp + 6]                      
    25E8  mov ax, 0xf                                 
    25EB  push ax                                     
    25EC  call sub_07E4                               
    25EF  mov sp, bp                                  
    25F1  jmp L_2609                                  
          ; jump table (switch at 2604, values 0..3, default L_2609)
          ;   case 0 -> L_24D2
          ;   case 1 -> L_2569
          ;   case 2 -> L_2597
          ;   case 3 -> L_25C5
L_25FB:
    25FB  mov si, ax                                  
    25FD  cmp si, 4                                   
    2600  jae L_2609                                  
    2602  shl si, 1                                   
    2604  jmp word ptr cs:[si + 0x25f3]               
L_2609:
    2609  add sp, 2                                   
    260C  pop bp                                      
    260D  ret                                         

;----------------------------------------------------------------------------
sub_260E:
    260E  push bp                                     
    260F  mov bp, sp                                  
    2611  xor ax, ax                                  
    2613  push ax                                     
    2614  push ax                                     
    2615  mov ax, 0xf                                 
    2618  push ax                                     
    2619  mov ax, 4                                   
    261C  push ax                                     
    261D  mov ax, 0x2b29                              
    2620  push ax                                     
    2621  mov ax, 0x2aec                              
    2624  push ax                                     
    2625  mov ax, 0xe                                 
    2628  push ax                                     
    2629  call sub_0804                               
    262C  mov sp, bp                                  
    262E  push word ptr [bp + 6]                      
    2631  push word ptr [bp + 4]                      
    2634  mov ax, 0xe                                 
    2637  push ax                                     
    2638  call sub_07B1                               
    263B  mov sp, bp                                  
    263D  pop bp                                      
    263E  ret                                         

;----------------------------------------------------------------------------
sub_263F:
    263F  push bp                                     
    2640  sub sp, 4                                   
    2643  mov bp, sp                                  
    2645  mov ax, word ptr [0x2700]                   
    2648  add ax, word ptr [0x2702]                   
    264C  cmp ax, 2                                   
    264F  mov word ptr [0x2700], ax                   
    2652  je L_2658                                   
    2654  test ax, ax                                 
    2656  jne L_265C                                  
L_2658:
    2658  neg word ptr [0x2702]                       
L_265C:
    265C  cmp word ptr [0x2700], 2                    
    2661  jle L_2669                                  
    2663  mov word ptr [0x2700], 2                    
L_2669:
    2669  mov ax, word ptr [0x2700]                   
    266C  test ax, ax                                 
    266E  jns L_2676                                  
    2670  mov word ptr [0x2700], 0                    
L_2676:
    2676  mov ax, word ptr [bp + 8]                   
    2679  jmp L_2BA5                                  
L_267C:
    267C  mov ax, word ptr [0x2700]                   
    267F  jmp L_274A                                  
L_2682:
    2682  cmp word ptr [bp + 0xe], 0                  
    2686  je L_26A7                                   
    2688  xor ax, ax                                  
    268A  push ax                                     
    268B  push ax                                     
    268C  mov ax, 0xf                                 
    268F  push ax                                     
    2690  mov ax, 4                                   
    2693  push ax                                     
    2694  mov ax, 0x2c95                              
    2697  push ax                                     
    2698  mov ax, 0x2c58                              
    269B  push ax                                     
    269C  xor ax, ax                                  
    269E  push ax                                     
    269F  call sub_0804                               
    26A2  mov sp, bp                                  
    26A4  jmp L_275F                                  
L_26A7:
    26A7  xor ax, ax                                  
    26A9  push ax                                     
    26AA  push ax                                     
    26AB  mov ax, 0xf                                 
    26AE  push ax                                     
    26AF  mov ax, 4                                   
    26B2  push ax                                     
    26B3  mov ax, 0x2e03                              
    26B6  push ax                                     
    26B7  mov ax, 0x2dc6                              
    26BA  push ax                                     
    26BB  xor ax, ax                                  
    26BD  push ax                                     
    26BE  call sub_0804                               
    26C1  mov sp, bp                                  
    26C3  jmp L_275F                                  
L_26C6:
    26C6  cmp word ptr [bp + 0xe], 0                  
    26CA  je L_26EA                                   
    26CC  xor ax, ax                                  
    26CE  push ax                                     
    26CF  push ax                                     
    26D0  mov ax, 0xf                                 
    26D3  push ax                                     
    26D4  mov ax, 4                                   
    26D7  push ax                                     
    26D8  mov ax, 0x2d0f                              
    26DB  push ax                                     
    26DC  mov ax, 0x2cd2                              
    26DF  push ax                                     
    26E0  xor ax, ax                                  
    26E2  push ax                                     
    26E3  call sub_0804                               
    26E6  mov sp, bp                                  
    26E8  jmp L_275F                                  
L_26EA:
    26EA  xor ax, ax                                  
    26EC  push ax                                     
    26ED  push ax                                     
    26EE  mov ax, 0xf                                 
    26F1  push ax                                     
    26F2  mov ax, 4                                   
    26F5  push ax                                     
    26F6  mov ax, 0x2e7d                              
    26F9  push ax                                     
    26FA  mov ax, 0x2e40                              
    26FD  push ax                                     
    26FE  xor ax, ax                                  
    2700  push ax                                     
    2701  call sub_0804                               
    2704  mov sp, bp                                  
    2706  jmp L_275F                                  
L_2708:
    2708  cmp word ptr [bp + 0xe], 0                  
    270C  je L_272C                                   
    270E  xor ax, ax                                  
    2710  push ax                                     
    2711  push ax                                     
    2712  mov ax, 0xf                                 
    2715  push ax                                     
    2716  mov ax, 4                                   
    2719  push ax                                     
    271A  mov ax, 0x2d89                              
    271D  push ax                                     
    271E  mov ax, 0x2d4c                              
    2721  push ax                                     
    2722  xor ax, ax                                  
    2724  push ax                                     
    2725  call sub_0804                               
    2728  mov sp, bp                                  
    272A  jmp L_275F                                  
L_272C:
    272C  xor ax, ax                                  
    272E  push ax                                     
    272F  push ax                                     
    2730  mov ax, 0xf                                 
    2733  push ax                                     
    2734  mov ax, 4                                   
    2737  push ax                                     
    2738  mov ax, 0x2ef7                              
    273B  push ax                                     
    273C  mov ax, 0x2eba                              
    273F  push ax                                     
    2740  xor ax, ax                                  
    2742  push ax                                     
    2743  call sub_0804                               
    2746  mov sp, bp                                  
    2748  jmp L_275F                                  
L_274A:
    274A  cmp ax, 2                                   
    274D  je L_2708                                   
    274F  cmp ax, 1                                   
    2752  jne L_2757                                  
    2754  jmp L_26C6                                  
L_2757:
    2757  cmp ax, 0                                   
    275A  jne L_275F                                  
    275C  jmp L_2682                                  
L_275F:
    275F  push word ptr [bp + 0xc]                    
    2762  push word ptr [bp + 0xa]                    
    2765  xor ax, ax                                  
    2767  push ax                                     
    2768  call sub_07E4                               
    276B  mov sp, bp                                  
    276D  mov word ptr [bp + 2], ax                   
    2770  jmp L_2BB9                                  
L_2773:
    2773  mov ax, word ptr [0x2700]                   
    2776  jmp L_2841                                  
L_2779:
    2779  cmp word ptr [bp + 0xe], 0                  
    277D  je L_279E                                   
    277F  xor ax, ax                                  
    2781  push ax                                     
    2782  push ax                                     
    2783  mov ax, 0xf                                 
    2786  push ax                                     
    2787  mov ax, 4                                   
    278A  push ax                                     
    278B  mov ax, 0x2f71                              
    278E  push ax                                     
    278F  mov ax, 0x2f34                              
    2792  push ax                                     
    2793  xor ax, ax                                  
    2795  push ax                                     
    2796  call sub_0804                               
    2799  mov sp, bp                                  
    279B  jmp L_2856                                  
L_279E:
    279E  xor ax, ax                                  
    27A0  push ax                                     
    27A1  push ax                                     
    27A2  mov ax, 0xf                                 
    27A5  push ax                                     
    27A6  mov ax, 4                                   
    27A9  push ax                                     
    27AA  mov ax, 0x30df                              
    27AD  push ax                                     
    27AE  mov ax, 0x30a2                              
    27B1  push ax                                     
    27B2  xor ax, ax                                  
    27B4  push ax                                     
    27B5  call sub_0804                               
    27B8  mov sp, bp                                  
    27BA  jmp L_2856                                  
L_27BD:
    27BD  cmp word ptr [bp + 0xe], 0                  
    27C1  je L_27E1                                   
    27C3  xor ax, ax                                  
    27C5  push ax                                     
    27C6  push ax                                     
    27C7  mov ax, 0xf                                 
    27CA  push ax                                     
    27CB  mov ax, 4                                   
    27CE  push ax                                     
    27CF  mov ax, 0x2feb                              
    27D2  push ax                                     
    27D3  mov ax, 0x2fae                              
    27D6  push ax                                     
    27D7  xor ax, ax                                  
    27D9  push ax                                     
    27DA  call sub_0804                               
    27DD  mov sp, bp                                  
    27DF  jmp L_2856                                  
L_27E1:
    27E1  xor ax, ax                                  
    27E3  push ax                                     
    27E4  push ax                                     
    27E5  mov ax, 0xf                                 
    27E8  push ax                                     
    27E9  mov ax, 4                                   
    27EC  push ax                                     
    27ED  mov ax, 0x3159                              
    27F0  push ax                                     
    27F1  mov ax, 0x311c                              
    27F4  push ax                                     
    27F5  xor ax, ax                                  
    27F7  push ax                                     
    27F8  call sub_0804                               
    27FB  mov sp, bp                                  
    27FD  jmp L_2856                                  
L_27FF:
    27FF  cmp word ptr [bp + 0xe], 0                  
    2803  je L_2823                                   
    2805  xor ax, ax                                  
    2807  push ax                                     
    2808  push ax                                     
    2809  mov ax, 0xf                                 
    280C  push ax                                     
    280D  mov ax, 4                                   
    2810  push ax                                     
    2811  mov ax, 0x3065                              
    2814  push ax                                     
    2815  mov ax, 0x3028                              
    2818  push ax                                     
    2819  xor ax, ax                                  
    281B  push ax                                     
    281C  call sub_0804                               
    281F  mov sp, bp                                  
    2821  jmp L_2856                                  
L_2823:
    2823  xor ax, ax                                  
    2825  push ax                                     
    2826  push ax                                     
    2827  mov ax, 0xf                                 
    282A  push ax                                     
    282B  mov ax, 4                                   
    282E  push ax                                     
    282F  mov ax, 0x31d3                              
    2832  push ax                                     
    2833  mov ax, 0x3196                              
    2836  push ax                                     
    2837  xor ax, ax                                  
    2839  push ax                                     
    283A  call sub_0804                               
    283D  mov sp, bp                                  
    283F  jmp L_2856                                  
L_2841:
    2841  cmp ax, 2                                   
    2844  je L_27FF                                   
    2846  cmp ax, 1                                   
    2849  jne L_284E                                  
    284B  jmp L_27BD                                  
L_284E:
    284E  cmp ax, 0                                   
    2851  jne L_2856                                  
    2853  jmp L_2779                                  
L_2856:
    2856  push word ptr [bp + 0xc]                    
    2859  push word ptr [bp + 0xa]                    
    285C  xor ax, ax                                  
    285E  push ax                                     
    285F  call sub_07E4                               
    2862  mov sp, bp                                  
    2864  mov word ptr [bp + 2], ax                   
    2867  jmp L_2BB9                                  
L_286A:
    286A  mov ax, word ptr [0x2700]                   
    286D  jmp L_2938                                  
L_2870:
    2870  cmp word ptr [bp + 0xe], 0                  
    2874  je L_2895                                   
    2876  xor ax, ax                                  
    2878  push ax                                     
    2879  push ax                                     
    287A  mov ax, 0xf                                 
    287D  push ax                                     
    287E  mov ax, 4                                   
    2881  push ax                                     
    2882  mov ax, 0x324d                              
    2885  push ax                                     
    2886  mov ax, 0x3210                              
    2889  push ax                                     
    288A  xor ax, ax                                  
    288C  push ax                                     
    288D  call sub_0804                               
    2890  mov sp, bp                                  
    2892  jmp L_294D                                  
L_2895:
    2895  xor ax, ax                                  
    2897  push ax                                     
    2898  push ax                                     
    2899  mov ax, 0xf                                 
    289C  push ax                                     
    289D  mov ax, 4                                   
    28A0  push ax                                     
    28A1  mov ax, 0x33f7                              
    28A4  push ax                                     
    28A5  mov ax, 0x33ba                              
    28A8  push ax                                     
    28A9  xor ax, ax                                  
    28AB  push ax                                     
    28AC  call sub_0804                               
    28AF  mov sp, bp                                  
    28B1  jmp L_294D                                  
L_28B4:
    28B4  cmp word ptr [bp + 0xe], 0                  
    28B8  je L_28D8                                   
    28BA  xor ax, ax                                  
    28BC  push ax                                     
    28BD  push ax                                     
    28BE  mov ax, 0xf                                 
    28C1  push ax                                     
    28C2  mov ax, 4                                   
    28C5  push ax                                     
    28C6  mov ax, 0x32c7                              
    28C9  push ax                                     
    28CA  mov ax, 0x328a                              
    28CD  push ax                                     
    28CE  xor ax, ax                                  
    28D0  push ax                                     
    28D1  call sub_0804                               
    28D4  mov sp, bp                                  
    28D6  jmp L_294D                                  
L_28D8:
    28D8  xor ax, ax                                  
    28DA  push ax                                     
    28DB  push ax                                     
    28DC  mov ax, 0xf                                 
    28DF  push ax                                     
    28E0  mov ax, 4                                   
    28E3  push ax                                     
    28E4  mov ax, 0x3471                              
    28E7  push ax                                     
    28E8  mov ax, 0x3434                              
    28EB  push ax                                     
    28EC  xor ax, ax                                  
    28EE  push ax                                     
    28EF  call sub_0804                               
    28F2  mov sp, bp                                  
    28F4  jmp L_294D                                  
L_28F6:
    28F6  cmp word ptr [bp + 0xe], 0                  
    28FA  je L_291A                                   
    28FC  xor ax, ax                                  
    28FE  push ax                                     
    28FF  push ax                                     
    2900  mov ax, 0xf                                 
    2903  push ax                                     
    2904  mov ax, 4                                   
    2907  push ax                                     
    2908  mov ax, 0x337d                              
    290B  push ax                                     
    290C  mov ax, 0x3340                              
    290F  push ax                                     
    2910  xor ax, ax                                  
    2912  push ax                                     
    2913  call sub_0804                               
    2916  mov sp, bp                                  
    2918  jmp L_294D                                  
L_291A:
    291A  xor ax, ax                                  
    291C  push ax                                     
    291D  push ax                                     
    291E  mov ax, 0xf                                 
    2921  push ax                                     
    2922  mov ax, 4                                   
    2925  push ax                                     
    2926  mov ax, 0x3527                              
    2929  push ax                                     
    292A  mov ax, 0x34ea                              
    292D  push ax                                     
    292E  xor ax, ax                                  
    2930  push ax                                     
    2931  call sub_0804                               
    2934  mov sp, bp                                  
    2936  jmp L_294D                                  
L_2938:
    2938  cmp ax, 2                                   
    293B  je L_28F6                                   
    293D  cmp ax, 1                                   
    2940  jne L_2945                                  
    2942  jmp L_28B4                                  
L_2945:
    2945  cmp ax, 0                                   
    2948  jne L_294D                                  
    294A  jmp L_2870                                  
L_294D:
    294D  push word ptr [bp + 0xc]                    
    2950  push word ptr [bp + 0xa]                    
    2953  xor ax, ax                                  
    2955  push ax                                     
    2956  call sub_07E4                               
    2959  mov sp, bp                                  
    295B  mov word ptr [bp + 2], ax                   
    295E  jmp L_2BB9                                  
L_2961:
    2961  mov ax, word ptr [0x2700]                   
    2964  jmp L_2A2F                                  
L_2967:
    2967  cmp word ptr [bp + 0xe], 0                  
    296B  je L_298C                                   
    296D  xor ax, ax                                  
    296F  push ax                                     
    2970  push ax                                     
    2971  mov ax, 0xf                                 
    2974  push ax                                     
    2975  mov ax, 4                                   
    2978  push ax                                     
    2979  mov ax, 0x35a1                              
    297C  push ax                                     
    297D  mov ax, 0x3564                              
    2980  push ax                                     
    2981  xor ax, ax                                  
    2983  push ax                                     
    2984  call sub_0804                               
    2987  mov sp, bp                                  
    2989  jmp L_2A44                                  
L_298C:
    298C  xor ax, ax                                  
    298E  push ax                                     
    298F  push ax                                     
    2990  mov ax, 0xf                                 
    2993  push ax                                     
    2994  mov ax, 4                                   
    2997  push ax                                     
    2998  mov ax, 0x370f                              
    299B  push ax                                     
    299C  mov ax, 0x36d2                              
    299F  push ax                                     
    29A0  xor ax, ax                                  
    29A2  push ax                                     
    29A3  call sub_0804                               
    29A6  mov sp, bp                                  
    29A8  jmp L_2A44                                  
L_29AB:
    29AB  cmp word ptr [bp + 0xe], 0                  
    29AF  je L_29CF                                   
    29B1  xor ax, ax                                  
    29B3  push ax                                     
    29B4  push ax                                     
    29B5  mov ax, 0xf                                 
    29B8  push ax                                     
    29B9  mov ax, 4                                   
    29BC  push ax                                     
    29BD  mov ax, 0x361b                              
    29C0  push ax                                     
    29C1  mov ax, 0x35de                              
    29C4  push ax                                     
    29C5  xor ax, ax                                  
    29C7  push ax                                     
    29C8  call sub_0804                               
    29CB  mov sp, bp                                  
    29CD  jmp L_2A44                                  
L_29CF:
    29CF  xor ax, ax                                  
    29D1  push ax                                     
    29D2  push ax                                     
    29D3  mov ax, 0xf                                 
    29D6  push ax                                     
    29D7  mov ax, 4                                   
    29DA  push ax                                     
    29DB  mov ax, 0x3789                              
    29DE  push ax                                     
    29DF  mov ax, 0x374c                              
    29E2  push ax                                     
    29E3  xor ax, ax                                  
    29E5  push ax                                     
    29E6  call sub_0804                               
    29E9  mov sp, bp                                  
    29EB  jmp L_2A44                                  
L_29ED:
    29ED  cmp word ptr [bp + 0xe], 0                  
    29F1  je L_2A11                                   
    29F3  xor ax, ax                                  
    29F5  push ax                                     
    29F6  push ax                                     
    29F7  mov ax, 0xf                                 
    29FA  push ax                                     
    29FB  mov ax, 4                                   
    29FE  push ax                                     
    29FF  mov ax, 0x3695                              
    2A02  push ax                                     
    2A03  mov ax, 0x3658                              
    2A06  push ax                                     
    2A07  xor ax, ax                                  
    2A09  push ax                                     
    2A0A  call sub_0804                               
    2A0D  mov sp, bp                                  
    2A0F  jmp L_2A44                                  
L_2A11:
    2A11  xor ax, ax                                  
    2A13  push ax                                     
    2A14  push ax                                     
    2A15  mov ax, 0xf                                 
    2A18  push ax                                     
    2A19  mov ax, 4                                   
    2A1C  push ax                                     
    2A1D  mov ax, 0x3803                              
    2A20  push ax                                     
    2A21  mov ax, 0x37c6                              
    2A24  push ax                                     
    2A25  xor ax, ax                                  
    2A27  push ax                                     
    2A28  call sub_0804                               
    2A2B  mov sp, bp                                  
    2A2D  jmp L_2A44                                  
L_2A2F:
    2A2F  cmp ax, 2                                   
    2A32  je L_29ED                                   
    2A34  cmp ax, 1                                   
    2A37  jne L_2A3C                                  
    2A39  jmp L_29AB                                  
L_2A3C:
    2A3C  cmp ax, 0                                   
    2A3F  jne L_2A44                                  
    2A41  jmp L_2967                                  
L_2A44:
    2A44  push word ptr [bp + 0xc]                    
    2A47  push word ptr [bp + 0xa]                    
    2A4A  xor ax, ax                                  
    2A4C  push ax                                     
    2A4D  call sub_07E4                               
    2A50  mov sp, bp                                  
    2A52  mov word ptr [bp + 2], ax                   
    2A55  jmp L_2BB9                                  
L_2A58:
    2A58  jmp L_2BB9                                  
L_2A5B:
    2A5B  xor ax, ax                                  
    2A5D  push ax                                     
    2A5E  push ax                                     
    2A5F  mov ax, 0xf                                 
    2A62  push ax                                     
    2A63  mov ax, 4                                   
    2A66  push ax                                     
    2A67  mov ax, 0x387d                              
    2A6A  push ax                                     
    2A6B  mov ax, 0x3840                              
    2A6E  push ax                                     
    2A6F  xor ax, ax                                  
    2A71  push ax                                     
    2A72  call sub_0804                               
    2A75  mov sp, bp                                  
    2A77  push word ptr [bp + 0xc]                    
    2A7A  push word ptr [bp + 0xa]                    
    2A7D  xor ax, ax                                  
    2A7F  push ax                                     
    2A80  call sub_07E4                               
    2A83  mov sp, bp                                  
    2A85  mov word ptr [bp + 2], ax                   
    2A88  jmp L_2BB9                                  
L_2A8B:
    2A8B  xor ax, ax                                  
    2A8D  push ax                                     
    2A8E  push ax                                     
    2A8F  mov ax, 0xf                                 
    2A92  push ax                                     
    2A93  mov ax, 4                                   
    2A96  push ax                                     
    2A97  mov ax, 0x38f7                              
    2A9A  push ax                                     
    2A9B  mov ax, 0x38ba                              
    2A9E  push ax                                     
    2A9F  xor ax, ax                                  
    2AA1  push ax                                     
    2AA2  call sub_0804                               
    2AA5  mov sp, bp                                  
    2AA7  push word ptr [bp + 0xc]                    
    2AAA  push word ptr [bp + 0xa]                    
    2AAD  xor ax, ax                                  
    2AAF  push ax                                     
    2AB0  call sub_07E4                               
    2AB3  mov sp, bp                                  
    2AB5  mov word ptr [bp + 2], ax                   
    2AB8  jmp L_2BB9                                  
L_2ABB:
    2ABB  xor ax, ax                                  
    2ABD  push ax                                     
    2ABE  push ax                                     
    2ABF  mov ax, 0xf                                 
    2AC2  push ax                                     
    2AC3  mov ax, 4                                   
    2AC6  push ax                                     
    2AC7  mov ax, 0x3971                              
    2ACA  push ax                                     
    2ACB  mov ax, 0x3934                              
    2ACE  push ax                                     
    2ACF  xor ax, ax                                  
    2AD1  push ax                                     
    2AD2  call sub_0804                               
    2AD5  mov sp, bp                                  
    2AD7  push word ptr [bp + 0xc]                    
    2ADA  push word ptr [bp + 0xa]                    
    2ADD  xor ax, ax                                  
    2ADF  push ax                                     
    2AE0  call sub_07E4                               
    2AE3  mov sp, bp                                  
    2AE5  mov word ptr [bp + 2], ax                   
    2AE8  jmp L_2BB9                                  
L_2AEB:
    2AEB  xor ax, ax                                  
    2AED  push ax                                     
    2AEE  push ax                                     
    2AEF  mov ax, 0xf                                 
    2AF2  push ax                                     
    2AF3  mov ax, 4                                   
    2AF6  push ax                                     
    2AF7  mov ax, 0x39eb                              
    2AFA  push ax                                     
    2AFB  mov ax, 0x39ae                              
    2AFE  push ax                                     
    2AFF  xor ax, ax                                  
    2B01  push ax                                     
    2B02  call sub_0804                               
    2B05  mov sp, bp                                  
    2B07  push word ptr [bp + 0xc]                    
    2B0A  push word ptr [bp + 0xa]                    
    2B0D  xor ax, ax                                  
    2B0F  push ax                                     
    2B10  call sub_07E4                               
    2B13  mov sp, bp                                  
    2B15  mov word ptr [bp + 2], ax                   
    2B18  jmp L_2BB9                                  
L_2B1B:
    2B1B  xor ax, ax                                  
    2B1D  push ax                                     
    2B1E  push ax                                     
    2B1F  mov ax, 0xf                                 
    2B22  push ax                                     
    2B23  mov ax, 4                                   
    2B26  push ax                                     
    2B27  mov ax, 0x3a65                              
    2B2A  push ax                                     
    2B2B  mov ax, 0x3a28                              
    2B2E  push ax                                     
    2B2F  xor ax, ax                                  
    2B31  push ax                                     
    2B32  call sub_0804                               
    2B35  mov sp, bp                                  
    2B37  push word ptr [bp + 0xc]                    
    2B3A  push word ptr [bp + 0xa]                    
    2B3D  xor ax, ax                                  
    2B3F  push ax                                     
    2B40  call sub_07E4                               
    2B43  mov sp, bp                                  
    2B45  mov word ptr [bp + 2], ax                   
    2B48  jmp L_2BB9                                  
L_2B4A:
    2B4A  xor ax, ax                                  
    2B4C  push ax                                     
    2B4D  push ax                                     
    2B4E  mov ax, 0xf                                 
    2B51  push ax                                     
    2B52  mov ax, 4                                   
    2B55  push ax                                     
    2B56  mov ax, 0x3adf                              
    2B59  push ax                                     
    2B5A  mov ax, 0x3aa2                              
    2B5D  push ax                                     
    2B5E  xor ax, ax                                  
    2B60  push ax                                     
    2B61  call sub_0804                               
    2B64  mov sp, bp                                  
    2B66  push word ptr [bp + 0xc]                    
    2B69  push word ptr [bp + 0xa]                    
    2B6C  xor ax, ax                                  
    2B6E  push ax                                     
    2B6F  call sub_07E4                               
    2B72  mov sp, bp                                  
    2B74  mov word ptr [bp + 2], ax                   
    2B77  jmp L_2BB9                                  
          ; value table (switch at 2BAF)
          ;   case 15 -> L_2B4A
          ;   case 14 -> L_2B1B
          ;   case 13 -> L_2AEB
          ;   case 12 -> L_2ABB
          ;   case 11 -> L_2A8B
          ;   case 10 -> L_2A5B
          ;   case -1 -> L_2A58
          ;   case 6 -> L_2961
          ;   case 2 -> L_286A
          ;   case 4 -> L_2773
          ;   case 0 -> L_267C
L_2BA5:
    2BA5  mov si, 0x28                                
L_2BA8:
    2BA8  cmp ax, word ptr cs:[si + 0x2b79]           
    2BAD  jne L_2BB4                                  
    2BAF  jmp word ptr cs:[si + 0x2b7b]               
L_2BB4:
    2BB4  sub si, 4                                   
    2BB7  jns L_2BA8                                  
L_2BB9:
    2BB9  mov ax, word ptr [bp + 2]                   
    2BBC  add sp, 4                                   
    2BBF  pop bp                                      
    2BC0  ret                                         

;----------------------------------------------------------------------------
sub_2BC1:
    2BC1  push bp                                     
    2BC2  sub sp, 4                                   
    2BC5  mov bp, sp                                  
    2BC7  mov word ptr [bp + 2], 0                    
L_2BCC:
    2BCC  mov ax, word ptr [bp + 2]                   
    2BCF  cmp ax, 6                                   
    2BD2  jge L_2BE6                                  
    2BD4  mov bx, 0x28                                
    2BD7  imul bx                                     
    2BD9  mov bx, ax                                  
    2BDB  mov word ptr [bx + 0x3b1c], 0               
    2BE1  inc word ptr [bp + 2]                       
    2BE4  jmp L_2BCC                                  
L_2BE6:
    2BE6  call sub_8A8D                               
    2BE9  shl ax, 1                                   
    2BEB  mov bx, 0x2d                                
    2BEE  sub bx, ax                                  
    2BF0  mov word ptr [0x3c0e], 0                    
    2BF6  mov word ptr [0x3c16], bx                   
    2BFA  call sub_8A8D                               
    2BFD  add ax, 5                                   
    2C00  mov word ptr [0x3c10], ax                   
    2C03  call sub_8A8D                               
    2C06  jmp L_2C34                                  
L_2C08:
    2C08  mov word ptr [0x3c12], 3                    
    2C0E  jmp L_2C47                                  
L_2C10:
    2C10  mov word ptr [0x3c12], 4                    
    2C16  jmp L_2C47                                  
L_2C18:
    2C18  mov word ptr [0x3c12], 5                    
    2C1E  jmp L_2C47                                  
          ; jump table (switch at 2C42, values 1..10, default L_2C47)
          ;   case 1 -> L_2C08
          ;   case 2 -> L_2C10
          ;   case 3 -> L_2C10
          ;   case 4 -> L_2C10
          ;   case 5 -> L_2C10
          ;   case 6 -> L_2C10
          ;   case 7 -> L_2C10
          ;   case 8 -> L_2C18
          ;   case 9 -> L_2C18
          ;   case 10 -> L_2C18
L_2C34:
    2C34  mov si, ax                                  
    2C36  sub si, 1                                   
    2C39  jb L_2C47                                   
    2C3B  cmp si, 0xa                                 
    2C3E  jae L_2C47                                  
    2C40  shl si, 1                                   
    2C42  jmp word ptr cs:[si + 0x2c20]               
L_2C47:
    2C47  mov word ptr [0x3c14], 0xa                  
    2C4D  mov word ptr [0x3c18], 1                    
    2C53  add sp, 4                                   
    2C56  pop bp                                      
    2C57  ret                                         

;----------------------------------------------------------------------------
sub_2C58:
    2C58  push bp                                     
    2C59  sub sp, 4                                   
    2C5C  mov bp, sp                                  
    2C5E  mov word ptr [bp + 2], 0                    
L_2C63:
    2C63  mov ax, word ptr [bp + 2]                   
    2C66  cmp ax, 6                                   
    2C69  jge L_2C8B                                  
    2C6B  mov ax, 0x28                                
    2C6E  imul word ptr [bp + 2]                      
    2C71  mov si, ax                                  
    2C73  cmp word ptr [si + 0x3b1c], 0               
    2C78  je L_2C86                                   
    2C7A  mov ax, word ptr [bp + 2]                   
    2C7D  add ax, 8                                   
    2C80  push ax                                     
    2C81  call sub_07D3                               
    2C84  mov sp, bp                                  
L_2C86:
    2C86  inc word ptr [bp + 2]                       
    2C89  jmp L_2C63                                  
L_2C8B:
    2C8B  add sp, 4                                   
    2C8E  pop bp                                      
    2C8F  ret                                         

;----------------------------------------------------------------------------
sub_2C90:
    2C90  push bp                                     
    2C91  sub sp, 6                                   
    2C94  mov bp, sp                                  
    2C96  mov ax, word ptr [0x3c14]                   
    2C99  test ax, ax                                 
    2C9B  jle L_2CA3                                  
    2C9D  dec word ptr [0x3c14]                       
    2CA1  jmp L_2CF3                                  
L_2CA3:
    2CA3  mov ax, word ptr [0x3c0e]                   
    2CA6  cmp ax, word ptr [0x3c10]                   
    2CAA  jge L_2CC6                                  
    2CAC  call sub_3ABB                               
    2CAF  cmp ax, word ptr [0x3c12]                   
    2CB3  jge L_2CC6                                  
    2CB5  call sub_5660                               
    2CB8  test ax, ax                                 
    2CBA  je L_2CC6                                   
    2CBC  call sub_55B5                               
    2CBF  test ax, ax                                 
    2CC1  jne L_2CC6                                  
    2CC3  call sub_2DD3                               
L_2CC6:
    2CC6  cmp word ptr [0x3c18], 0                    
    2CCB  je L_2CF3                                   
    2CCD  mov ax, word ptr [0x3c0e]                   
    2CD0  cmp ax, word ptr [0x3c10]                   
    2CD4  jne L_2CF3                                  
    2CD6  cmp word ptr [0x3c14], 0                    
    2CDB  jne L_2CF3                                  
    2CDD  call sub_5660                               
    2CE0  test ax, ax                                 
    2CE2  je L_2CF3                                   
    2CE4  mov word ptr [0x3c18], 0                    
    2CEA  mov ax, 1                                   
    2CED  push ax                                     
    2CEE  call sub_5510                               
    2CF1  mov sp, bp                                  
L_2CF3:
    2CF3  mov word ptr [bp + 4], 0                    
L_2CF8:
    2CF8  mov ax, word ptr [bp + 4]                   
    2CFB  cmp ax, 6                                   
    2CFE  jl L_2D03                                   
    2D00  jmp L_2DCE                                  
L_2D03:
    2D03  mov bx, 0x28                                
    2D06  imul bx                                     
    2D08  mov bx, ax                                  
    2D0A  mov word ptr [bp], ax                       
    2D0D  cmp word ptr [bx + 0x3b1c], 0               
    2D12  jne L_2D17                                  
    2D14  jmp L_2DC8                                  
L_2D17:
    2D17  mov word ptr [bp], bx                       
    2D1A  call sub_8A8D                               
    2D1D  mov bx, 0xa                                 
    2D20  sub bx, ax                                  
    2D22  mov si, word ptr [bp]                       
    2D25  mov ax, word ptr [si + 0x3b34]              
    2D29  cmp ax, bx                                  
    2D2B  jle L_2D4F                                  
    2D2D  mov ax, word ptr [bp + 4]                   
    2D30  mov bx, 0x28                                
    2D33  imul bx                                     
    2D35  mov si, ax                                  
    2D37  cmp word ptr [si + 0x3b32], 1               
    2D3C  jne L_2D4F                                  
    2D3E  mov ax, word ptr [bp + 4]                   
    2D41  imul bx                                     
    2D43  mov si, ax                                  
    2D45  xor bx, bx                                  
    2D47  mov word ptr [si + 0x3b34], bx              
    2D4B  mov word ptr [si + 0x3b32], bx              
L_2D4F:
    2D4F  mov ax, word ptr [bp + 4]                   
    2D52  mov bx, 0x28                                
    2D55  imul bx                                     
    2D57  mov bx, ax                                  
    2D59  mov word ptr [bp], ax                       
    2D5C  cmp word ptr [bx + 0x3b30], 0               
    2D61  je L_2DC0                                   
    2D63  cmp word ptr [bx + 0x3b2e], 0               
    2D68  jne L_2DB0                                  
    2D6A  push word ptr [bp + 4]                      
    2D6D  call sub_2E75                               
    2D70  mov sp, bp                                  
    2D72  mov ax, word ptr [bp + 4]                   
    2D75  mov bx, 0x28                                
    2D78  imul bx                                     
    2D7A  mov bx, ax                                  
    2D7C  cmp word ptr [bx + 0x3b30], 0               
    2D81  je L_2DC8                                   
    2D83  call sub_8A8D                               
    2D86  mov bx, 0xf                                 
    2D89  sub bx, ax                                  
    2D8B  push bx                                     
    2D8C  call sub_177F                               
    2D8F  mov sp, bp                                  
    2D91  test ax, ax                                 
    2D93  jne L_2DC8                                  
    2D95  mov ax, word ptr [bp + 4]                   
    2D98  mov bx, 0x28                                
    2D9B  imul bx                                     
    2D9D  mov bx, ax                                  
    2D9F  cmp word ptr [bx + 0x3b32], 0               
    2DA4  je L_2DC8                                   
    2DA6  push word ptr [bp + 4]                      
    2DA9  call sub_2E75                               
    2DAC  mov sp, bp                                  
    2DAE  jmp L_2DC8                                  
L_2DB0:
    2DB0  mov ax, word ptr [bp + 4]                   
    2DB3  mov bx, 0x28                                
    2DB6  imul bx                                     
    2DB8  mov bx, ax                                  
    2DBA  dec word ptr [bx + 0x3b2e]                  
    2DBE  jmp L_2DC8                                  
L_2DC0:
    2DC0  push word ptr [bp + 4]                      
    2DC3  call sub_3682                               
    2DC6  mov sp, bp                                  
L_2DC8:
    2DC8  inc word ptr [bp + 4]                       
    2DCB  jmp L_2CF8                                  
L_2DCE:
    2DCE  add sp, 6                                   
    2DD1  pop bp                                      
    2DD2  ret                                         

;----------------------------------------------------------------------------
sub_2DD3:
    2DD3  push bp                                     
    2DD4  sub sp, 0xa                                 
    2DD7  mov bp, sp                                  
    2DD9  mov word ptr [bp + 8], 0                    
L_2DDE:
    2DDE  mov ax, word ptr [bp + 8]                   
    2DE1  cmp ax, 6                                   
    2DE4  jl L_2DE9                                   
    2DE6  jmp L_2E70                                  
L_2DE9:
    2DE9  mov ax, 0x28                                
    2DEC  imul word ptr [bp + 8]                      
    2DEF  mov si, ax                                  
    2DF1  cmp word ptr [si + 0x3b1c], 0               
    2DF6  mov word ptr [bp], ax                       
    2DF9  jne L_2E6A                                  
    2DFB  mov bx, 1                                   
    2DFE  mov word ptr [si + 0x3b1c], bx              
    2E02  mov word ptr [si + 0x3b30], bx              
    2E06  xor bx, bx                                  
    2E08  mov word ptr [si + 0x3b2e], bx              
    2E0C  mov bx, 1                                   
    2E0F  mov word ptr [si + 0x3b32], bx              
    2E13  xor bx, bx                                  
    2E15  mov word ptr [si + 0x3b34], bx              
    2E19  mov word ptr [si + 0x3b22], 0xe             
    2E1F  mov word ptr [si + 0x3b24], bx              
    2E23  mov word ptr [si + 0x3b1e], 0x124           
    2E29  mov word ptr [si + 0x3b20], 0x12            
    2E2F  mov word ptr [si + 0x3b26], bx              
    2E33  mov word ptr [si + 0x3b28], bx              
    2E37  mov bx, 4                                   
    2E3A  mov word ptr [si + 0x3b2a], bx              
    2E3E  mov word ptr [si + 0x3b2c], bx              
    2E42  inc word ptr [0x3c0e]                       
    2E46  mov bx, word ptr [0x3c16]                   
    2E4A  mov word ptr [si + 0x3b3c], 5               
    2E50  mov cx, word ptr [bp + 8]                   
    2E53  add cx, 8                                   
    2E56  push word ptr [si + 0x3b20]                 
    2E5A  push word ptr [si + 0x3b1e]                 
    2E5E  push cx                                     
    2E5F  mov word ptr [0x3c14], bx                   
    2E63  call sub_07B1                               
    2E66  mov sp, bp                                  
    2E68  jmp L_2E70                                  
L_2E6A:
    2E6A  inc word ptr [bp + 8]                       
    2E6D  jmp L_2DDE                                  
L_2E70:
    2E70  add sp, 0xa                                 
    2E73  pop bp                                      
    2E74  ret                                         

;----------------------------------------------------------------------------
sub_2E75:
    2E75  push bp                                     
    2E76  sub sp, 0x20                                
    2E79  mov bp, sp                                  
    2E7B  mov ax, word ptr [bp + 0x24]                
    2E7E  mov bx, 0x28                                
    2E81  imul bx                                     
    2E83  mov bx, ax                                  
    2E85  mov cx, word ptr [bx + 0x3b1e]              
    2E89  mov dx, word ptr [bx + 0x3b20]              
    2E8D  cmp word ptr [bx + 0x3b26], 0               
    2E92  mov word ptr [bp], ax                       
    2E95  mov word ptr [bp + 0x10], cx                
    2E98  mov word ptr [bp + 0x12], dx                
    2E9B  je L_2EA0                                   
    2E9D  jmp L_316A                                  
L_2EA0:
    2EA0  cmp word ptr [bx + 0x3b28], 0               
    2EA5  je L_2EAA                                   
    2EA7  jmp L_316A                                  
L_2EAA:
    2EAA  mov ax, word ptr [bp + 0x24]                
    2EAD  mov bx, 0x28                                
    2EB0  imul bx                                     
    2EB2  mov bx, ax                                  
    2EB4  mov word ptr [bp], bx                       
    2EB7  call sub_8A8D                               
    2EBA  shl ax, 1                                   
    2EBC  add ax, 0x1e                                
    2EBF  mov si, word ptr [bp]                       
    2EC2  mov bx, word ptr [si + 0x3b34]              
    2EC6  cmp bx, ax                                  
    2EC8  jle L_2EEE                                  
    2ECA  mov ax, word ptr [bp + 0x24]                
    2ECD  mov bx, 0x28                                
    2ED0  imul bx                                     
    2ED2  mov si, ax                                  
    2ED4  cmp word ptr [si + 0x3b32], 0               
    2ED9  jne L_2EEE                                  
    2EDB  mov ax, word ptr [bp + 0x24]                
    2EDE  imul bx                                     
    2EE0  mov si, ax                                  
    2EE2  mov word ptr [si + 0x3b34], 0               
    2EE8  mov word ptr [si + 0x3b32], 1               
L_2EEE:
    2EEE  call sub_5658                               
    2EF1  mov word ptr [bp], ax                       
    2EF4  mov ax, word ptr [bp + 0x24]                
    2EF7  mov bx, 0x28                                
    2EFA  imul bx                                     
    2EFC  mov bx, ax                                  
    2EFE  mov ax, word ptr [bp]                       
    2F01  sub ax, word ptr [bx + 0x3b20]              
    2F05  push ax                                     
    2F06  call sub_0227                               
    2F09  mov sp, bp                                  
    2F0B  mov word ptr [bp + 2], ax                   
    2F0E  call sub_5650                               
    2F11  mov word ptr [bp + 4], ax                   
    2F14  mov ax, word ptr [bp + 0x24]                
    2F17  mov bx, 0x28                                
    2F1A  imul bx                                     
    2F1C  mov bx, ax                                  
    2F1E  mov ax, word ptr [bp + 4]                   
    2F21  sub ax, word ptr [bx + 0x3b1e]              
    2F25  push ax                                     
    2F26  call sub_0227                               
    2F29  mov sp, bp                                  
    2F2B  mov bx, word ptr [bp + 2]                   
    2F2E  cmp bx, ax                                  
    2F30  jle L_2F92                                  
    2F32  call sub_5658                               
    2F35  mov word ptr [bp], ax                       
    2F38  mov ax, word ptr [bp + 0x24]                
    2F3B  mov bx, 0x28                                
    2F3E  imul bx                                     
    2F40  mov bx, ax                                  
    2F42  mov ax, word ptr [bp]                       
    2F45  cmp ax, word ptr [bx + 0x3b20]              
    2F49  jge L_2F57                                  
    2F4B  mov word ptr [bp + 0x16], 2                 
    2F50  mov word ptr [bp + 0x1c], 6                 
    2F55  jmp L_2F61                                  
L_2F57:
    2F57  mov word ptr [bp + 0x16], 6                 
    2F5C  mov word ptr [bp + 0x1c], 2                 
L_2F61:
    2F61  call sub_5650                               
    2F64  mov word ptr [bp], ax                       
    2F67  mov ax, word ptr [bp + 0x24]                
    2F6A  mov bx, 0x28                                
    2F6D  imul bx                                     
    2F6F  mov bx, ax                                  
    2F71  mov ax, word ptr [bp]                       
    2F74  cmp ax, word ptr [bx + 0x3b1e]              
    2F78  jge L_2F86                                  
    2F7A  mov word ptr [bp + 0x18], 4                 
    2F7F  mov word ptr [bp + 0x1a], 0                 
    2F84  jmp L_2FF0                                  
L_2F86:
    2F86  mov word ptr [bp + 0x18], 0                 
    2F8B  mov word ptr [bp + 0x1a], 4                 
    2F90  jmp L_2FF0                                  
L_2F92:
    2F92  call sub_5650                               
    2F95  mov word ptr [bp], ax                       
    2F98  mov ax, word ptr [bp + 0x24]                
    2F9B  mov bx, 0x28                                
    2F9E  imul bx                                     
    2FA0  mov bx, ax                                  
    2FA2  mov ax, word ptr [bp]                       
    2FA5  cmp ax, word ptr [bx + 0x3b1e]              
    2FA9  jge L_2FB7                                  
    2FAB  mov word ptr [bp + 0x16], 4                 
    2FB0  mov word ptr [bp + 0x1c], 0                 
    2FB5  jmp L_2FC1                                  
L_2FB7:
    2FB7  mov word ptr [bp + 0x16], 0                 
    2FBC  mov word ptr [bp + 0x1c], 4                 
L_2FC1:
    2FC1  call sub_5658                               
    2FC4  mov word ptr [bp], ax                       
    2FC7  mov ax, word ptr [bp + 0x24]                
    2FCA  mov bx, 0x28                                
    2FCD  imul bx                                     
    2FCF  mov bx, ax                                  
    2FD1  mov ax, word ptr [bp]                       
    2FD4  cmp ax, word ptr [bx + 0x3b20]              
    2FD8  jge L_2FE6                                  
    2FDA  mov word ptr [bp + 0x18], 2                 
    2FDF  mov word ptr [bp + 0x1a], 6                 
    2FE4  jmp L_2FF0                                  
L_2FE6:
    2FE6  mov word ptr [bp + 0x18], 6                 
    2FEB  mov word ptr [bp + 0x1a], 2                 
L_2FF0:
    2FF0  call sub_55B5                               
    2FF3  test ax, ax                                 
    2FF5  je L_3012                                   
    2FF7  mov ax, word ptr [bp + 0x16]                
    2FFA  mov bx, word ptr [bp + 0x1c]                
    2FFD  mov cx, word ptr [bp + 0x18]                
    3000  mov dx, word ptr [bp + 0x1a]                
    3003  mov word ptr [bp + 0x1c], ax                
    3006  mov word ptr [bp + 0x1a], cx                
    3009  mov word ptr [bp + 0x1e], cx                
    300C  mov word ptr [bp + 0x18], dx                
    300F  mov word ptr [bp + 0x16], bx                
L_3012:
    3012  mov ax, word ptr [bp + 0x24]                
    3015  mov bx, 0x28                                
    3018  imul bx                                     
    301A  mov bx, ax                                  
    301C  push word ptr [bx + 0x3b2a]                 
    3020  call sub_55BD                               
    3023  mov sp, bp                                  
    3025  cmp ax, word ptr [bp + 0x16]                
    3028  mov word ptr [bp + 0x14], ax                
    302B  jne L_3042                                  
    302D  mov bx, word ptr [bp + 0x18]                
    3030  mov cx, word ptr [bp + 0x1a]                
    3033  mov dx, word ptr [bp + 0x1c]                
    3036  mov word ptr [bp + 0x1c], ax                
    3039  mov word ptr [bp + 0x18], cx                
    303C  mov word ptr [bp + 0x1a], dx                
    303F  mov word ptr [bp + 0x16], bx                
L_3042:
    3042  mov ax, word ptr [bp + 0x14]                
    3045  cmp ax, word ptr [bp + 0x18]                
    3048  jne L_3059                                  
    304A  mov bx, word ptr [bp + 0x1a]                
    304D  mov cx, word ptr [bp + 0x1c]                
    3050  mov word ptr [bp + 0x1c], ax                
    3053  mov word ptr [bp + 0x1a], cx                
    3056  mov word ptr [bp + 0x18], bx                
L_3059:
    3059  mov ax, word ptr [bp + 0x14]                
    305C  cmp ax, word ptr [bp + 0x1a]                
    305F  jne L_306A                                  
    3061  mov bx, word ptr [bp + 0x1c]                
    3064  mov word ptr [bp + 0x1c], ax                
    3067  mov word ptr [bp + 0x1a], bx                
L_306A:
    306A  call sub_8A8D                               
    306D  add ax, 5                                   
    3070  push ax                                     
    3071  call sub_177F                               
    3074  mov sp, bp                                  
    3076  dec ax                                      
    3077  jne L_3090                                  
    3079  call sub_8A8D                               
    307C  cmp ax, 6                                   
    307F  jge L_3090                                  
    3081  mov ax, word ptr [bp + 0x16]                
    3084  mov bx, word ptr [bp + 0x1a]                
    3087  mov word ptr [bp + 0x1a], ax                
    308A  mov word ptr [bp + 0x1e], ax                
    308D  mov word ptr [bp + 0x16], bx                
L_3090:
    3090  mov ax, word ptr [bp + 0x24]                
    3093  mov bx, 0x28                                
    3096  imul bx                                     
    3098  mov bx, ax                                  
    309A  push word ptr [bx + 0x3b24]                 
    309E  push word ptr [bx + 0x3b22]                 
    30A2  push word ptr [bp + 0x16]                   
    30A5  call sub_3815                               
    30A8  mov sp, bp                                  
    30AA  test ax, ax                                 
    30AC  je L_30B6                                   
    30AE  mov ax, word ptr [bp + 0x16]                
    30B1  mov word ptr [bp + 0x14], ax                
    30B4  jmp L_3128                                  
L_30B6:
    30B6  mov ax, word ptr [bp + 0x24]                
    30B9  mov bx, 0x28                                
    30BC  imul bx                                     
    30BE  mov bx, ax                                  
    30C0  push word ptr [bx + 0x3b24]                 
    30C4  push word ptr [bx + 0x3b22]                 
    30C8  push word ptr [bp + 0x18]                   
    30CB  call sub_3815                               
    30CE  mov sp, bp                                  
    30D0  test ax, ax                                 
    30D2  je L_30DC                                   
    30D4  mov ax, word ptr [bp + 0x18]                
    30D7  mov word ptr [bp + 0x14], ax                
    30DA  jmp L_3128                                  
L_30DC:
    30DC  mov ax, word ptr [bp + 0x24]                
    30DF  mov bx, 0x28                                
    30E2  imul bx                                     
    30E4  mov bx, ax                                  
    30E6  push word ptr [bx + 0x3b24]                 
    30EA  push word ptr [bx + 0x3b22]                 
    30EE  push word ptr [bp + 0x1a]                   
    30F1  call sub_3815                               
    30F4  mov sp, bp                                  
    30F6  test ax, ax                                 
    30F8  je L_3102                                   
    30FA  mov ax, word ptr [bp + 0x1a]                
    30FD  mov word ptr [bp + 0x14], ax                
    3100  jmp L_3128                                  
L_3102:
    3102  mov ax, word ptr [bp + 0x24]                
    3105  mov bx, 0x28                                
    3108  imul bx                                     
    310A  mov bx, ax                                  
    310C  push word ptr [bx + 0x3b24]                 
    3110  push word ptr [bx + 0x3b22]                 
    3114  push word ptr [bp + 0x1c]                   
    3117  call sub_3815                               
    311A  mov sp, bp                                  
    311C  test ax, ax                                 
    311E  je L_3128                                   
    3120  mov ax, word ptr [bp + 0x1c]                
    3123  mov word ptr [bp + 0x14], ax                
    3126  jmp L_3128                                  
L_3128:
    3128  mov ax, word ptr [bp + 0x24]                
    312B  mov bx, 0x28                                
    312E  imul bx                                     
    3130  mov bx, ax                                  
    3132  cmp word ptr [bx + 0x3b32], 0               
    3137  jne L_313F                                  
    3139  mov ax, word ptr [bp + 0x16]                
    313C  mov word ptr [bp + 0x14], ax                
L_313F:
    313F  mov ax, word ptr [bp + 0x24]                
    3142  mov bx, 0x28                                
    3145  imul bx                                     
    3147  mov bx, ax                                  
    3149  mov cx, word ptr [bx + 0x3b2a]              
    314D  cmp cx, word ptr [bp + 0x14]                
    3150  mov word ptr [bp], ax                       
    3153  je L_3159                                   
    3155  inc word ptr [bx + 0x3b2e]                  
L_3159:
    3159  mov ax, word ptr [bp + 0x24]                
    315C  mov bx, 0x28                                
    315F  imul bx                                     
    3161  mov bx, ax                                  
    3163  mov ax, word ptr [bp + 0x14]                
    3166  mov word ptr [bx + 0x3b2a], ax              
L_316A:
    316A  mov ax, word ptr [bp + 0x24]                
    316D  mov bx, 0x28                                
    3170  imul bx                                     
    3172  mov bx, ax                                  
    3174  cmp word ptr [bx + 0x3b1e], 0x124           
    317A  mov word ptr [bp], ax                       
    317D  jne L_3186                                  
    317F  cmp word ptr [bx + 0x3b2a], 0               
    3184  je L_31D8                                   
L_3186:
    3186  mov ax, word ptr [bp + 0x24]                
    3189  mov bx, 0x28                                
    318C  imul bx                                     
    318E  mov bx, ax                                  
    3190  cmp word ptr [bx + 0x3b1e], 0xc             
    3195  mov word ptr [bp], ax                       
    3198  jne L_31A1                                  
    319A  cmp word ptr [bx + 0x3b2a], 4               
    319F  je L_31D8                                   
L_31A1:
    31A1  mov ax, word ptr [bp + 0x24]                
    31A4  mov bx, 0x28                                
    31A7  imul bx                                     
    31A9  mov bx, ax                                  
    31AB  cmp word ptr [bx + 0x3b20], 0xb4            
    31B1  mov word ptr [bp], ax                       
    31B4  jne L_31BD                                  
    31B6  cmp word ptr [bx + 0x3b2a], 6               
    31BB  je L_31D8                                   
L_31BD:
    31BD  mov ax, word ptr [bp + 0x24]                
    31C0  mov bx, 0x28                                
    31C3  imul bx                                     
    31C5  mov bx, ax                                  
    31C7  cmp word ptr [bx + 0x3b20], 0x12            
    31CC  mov word ptr [bp], ax                       
    31CF  jne L_31E8                                  
    31D1  cmp word ptr [bx + 0x3b2a], 2               
    31D6  jne L_31E8                                  
L_31D8:
    31D8  mov ax, word ptr [bp + 0x24]                
    31DB  mov bx, 0x28                                
    31DE  imul bx                                     
    31E0  mov bx, ax                                  
    31E2  mov word ptr [bx + 0x3b2a], 0xffff          
L_31E8:
    31E8  mov ax, word ptr [bp + 0x24]                
    31EB  mov bx, 0x28                                
    31EE  imul bx                                     
    31F0  mov bx, ax                                  
    31F2  cmp word ptr [bx + 0x3b2a], 4               
    31F7  mov word ptr [bp], ax                       
    31FA  je L_3203                                   
    31FC  cmp word ptr [bx + 0x3b2a], 0               
    3201  jne L_3215                                  
L_3203:
    3203  mov ax, word ptr [bp + 0x24]                
    3206  mov bx, 0x28                                
    3209  imul bx                                     
    320B  mov bx, ax                                  
    320D  mov ax, word ptr [bx + 0x3b2a]              
    3211  mov word ptr [bx + 0x3b2c], ax              
L_3215:
    3215  mov ax, word ptr [bp + 0x24]                
    3218  mov bx, 0x28                                
    321B  imul bx                                     
    321D  mov bx, ax                                  
    321F  cmp word ptr [bx + 0x3b32], 0               
    3224  mov word ptr [bp], ax                       
    3227  jne L_323A                                  
    3229  push word ptr [bx + 0x3b2a]                 
    322D  push word ptr [bx + 0x3b20]                 
    3231  push word ptr [bx + 0x3b1e]                 
    3235  call sub_6DFE                               
    3238  mov sp, bp                                  
L_323A:
    323A  mov ax, word ptr [bp + 0x24]                
    323D  mov bx, 0x28                                
    3240  imul bx                                     
    3242  mov bx, ax                                  
    3244  mov ax, word ptr [bx + 0x3b2a]              
    3248  jmp L_3323                                  
L_324B:
    324B  mov ax, word ptr [bp + 0x24]                
    324E  mov bx, 0x28                                
    3251  imul bx                                     
    3253  mov bx, ax                                  
    3255  cmp word ptr [bx + 0x3b32], 0               
    325A  mov word ptr [bp], ax                       
    325D  jne L_326C                                  
    325F  push word ptr [bx + 0x3b20]                 
    3263  push word ptr [bx + 0x3b1e]                 
    3267  call sub_21CC                               
    326A  mov sp, bp                                  
L_326C:
    326C  mov ax, word ptr [bp + 0x24]                
    326F  mov bx, 0x28                                
    3272  imul bx                                     
    3274  mov bx, ax                                  
    3276  add word ptr [bx + 0x3b1e], 4               
    327B  jmp L_3331                                  
L_327E:
    327E  mov ax, word ptr [bp + 0x24]                
    3281  mov bx, 0x28                                
    3284  imul bx                                     
    3286  mov bx, ax                                  
    3288  cmp word ptr [bx + 0x3b32], 0               
    328D  mov word ptr [bp], ax                       
    3290  jne L_329F                                  
    3292  push word ptr [bx + 0x3b20]                 
    3296  push word ptr [bx + 0x3b1e]                 
    329A  call sub_2214                               
    329D  mov sp, bp                                  
L_329F:
    329F  mov ax, word ptr [bp + 0x24]                
    32A2  mov bx, 0x28                                
    32A5  imul bx                                     
    32A7  mov bx, ax                                  
    32A9  sub word ptr [bx + 0x3b1e], 4               
    32AE  jmp L_3331                                  
L_32B1:
    32B1  mov ax, word ptr [bp + 0x24]                
    32B4  mov bx, 0x28                                
    32B7  imul bx                                     
    32B9  mov bx, ax                                  
    32BB  cmp word ptr [bx + 0x3b32], 0               
    32C0  mov word ptr [bp], ax                       
    32C3  jne L_32D2                                  
    32C5  push word ptr [bx + 0x3b20]                 
    32C9  push word ptr [bx + 0x3b1e]                 
    32CD  call sub_225C                               
    32D0  mov sp, bp                                  
L_32D2:
    32D2  mov ax, word ptr [bp + 0x24]                
    32D5  mov bx, 0x28                                
    32D8  imul bx                                     
    32DA  mov bx, ax                                  
    32DC  sub word ptr [bx + 0x3b20], 3               
    32E1  jmp L_3331                                  
L_32E3:
    32E3  mov ax, word ptr [bp + 0x24]                
    32E6  mov bx, 0x28                                
    32E9  imul bx                                     
    32EB  mov bx, ax                                  
    32ED  cmp word ptr [bx + 0x3b32], 0               
    32F2  mov word ptr [bp], ax                       
    32F5  jne L_3304                                  
    32F7  push word ptr [bx + 0x3b20]                 
    32FB  push word ptr [bx + 0x3b1e]                 
    32FF  call sub_22A2                               
    3302  mov sp, bp                                  
L_3304:
    3304  mov ax, word ptr [bp + 0x24]                
    3307  mov bx, 0x28                                
    330A  imul bx                                     
    330C  mov bx, ax                                  
    330E  add word ptr [bx + 0x3b20], 3               
    3313  jmp L_3331                                  
          ; jump table (switch at 332C, values 0..6, default L_3331)
          ;   case 0 -> L_324B
          ;   case 1 -> L_3331
          ;   case 2 -> L_32B1
          ;   case 3 -> L_3331
          ;   case 4 -> L_327E
          ;   case 5 -> L_3331
          ;   case 6 -> L_32E3
L_3323:
    3323  mov si, ax                                  
    3325  cmp si, 7                                   
    3328  jae L_3331                                  
    332A  shl si, 1                                   
    332C  jmp word ptr cs:[si + 0x3315]               
L_3331:
    3331  mov ax, word ptr [bp + 0x24]                
    3334  mov bx, 0x28                                
    3337  imul bx                                     
    3339  mov bx, ax                                  
    333B  cmp word ptr [bx + 0x3b32], 0               
    3340  mov word ptr [bp], ax                       
    3343  jne L_33A9                                  
    3345  mov cx, word ptr [bx + 0x3b1e]              
    3349  sub cx, 0xc                                 
    334C  mov ax, cx                                  
    334E  mov bx, 0x14                                
    3351  cdq                                         
    3352  idiv bx                                     
    3354  mov bx, word ptr [bp]                       
    3357  mov cx, word ptr [bx + 0x3b20]              
    335B  sub cx, 0x12                                
    335E  mov word ptr [bp + 2], ax                   
    3361  mov ax, cx                                  
    3363  mov bx, 0x12                                
    3366  cdq                                         
    3367  idiv bx                                     
    3369  mov bx, word ptr [bp]                       
    336C  mov cx, word ptr [bx + 0x3b1e]              
    3370  sub cx, 0xc                                 
    3373  mov word ptr [bp + 4], ax                   
    3376  mov ax, cx                                  
    3378  mov bx, 0x14                                
    337B  cdq                                         
    337C  idiv bx                                     
    337E  mov bx, word ptr [bp]                       
    3381  mov cx, word ptr [bx + 0x3b20]              
    3385  sub cx, 0x12                                
    3388  mov word ptr [bp + 6], dx                   
    338B  mov ax, cx                                  
    338D  mov bx, 0x12                                
    3390  cdq                                         
    3391  idiv bx                                     
    3393  mov bx, word ptr [bp]                       
    3396  push word ptr [bx + 0x3b2a]                 
    339A  push dx                                     
    339B  push word ptr [bp + 6]                      
    339E  push word ptr [bp + 4]                      
    33A1  push word ptr [bp + 2]                      
    33A4  call sub_57F1                               
    33A7  mov sp, bp                                  
L_33A9:
    33A9  call sub_5660                               
    33AC  test ax, ax                                 
    33AE  jne L_33C8                                  
    33B0  mov ax, word ptr [bp + 0x24]                
    33B3  mov bx, 0x28                                
    33B6  imul bx                                     
    33B8  mov bx, ax                                  
    33BA  mov cx, word ptr [bp + 0x10]                
    33BD  mov word ptr [bx + 0x3b1e], cx              
    33C1  mov ax, word ptr [bp + 0x12]                
    33C4  mov word ptr [bx + 0x3b20], ax              
L_33C8:
    33C8  mov ax, word ptr [bp + 0x24]                
    33CB  mov bx, 0x28                                
    33CE  imul bx                                     
    33D0  mov bx, ax                                  
    33D2  mov word ptr [bp], ax                       
    33D5  cmp word ptr [bx + 0x3b3c], 0               
    33DA  je L_33EE                                   
    33DC  dec word ptr [bx + 0x3b3c]                  
    33E0  mov cx, word ptr [bp + 0x10]                
    33E3  mov word ptr [bx + 0x3b1e], cx              
    33E7  mov ax, word ptr [bp + 0x12]                
    33EA  mov word ptr [bx + 0x3b20], ax              
L_33EE:
    33EE  mov ax, word ptr [bp + 0x24]                
    33F1  mov bx, 0x28                                
    33F4  imul bx                                     
    33F6  mov bx, ax                                  
    33F8  cmp word ptr [bx + 0x3b32], 0               
    33FD  mov word ptr [bp], ax                       
    3400  jne L_3417                                  
    3402  cmp word ptr [bx + 0x3b34], 0x64            
    3407  jge L_3417                                  
    3409  mov ax, word ptr [bp + 0x24]                
    340C  mov bx, 0x28                                
    340F  imul bx                                     
    3411  mov bx, ax                                  
    3413  inc word ptr [bx + 0x3b34]                  
L_3417:
    3417  mov word ptr [bp + 0xe], 1                  
    341C  mov ax, word ptr [bp + 0x24]                
    341F  mov bx, 0x28                                
    3422  imul bx                                     
    3424  mov bx, ax                                  
    3426  push word ptr [bx + 0x3b20]                 
    342A  push word ptr [bx + 0x3b1e]                 
    342E  push word ptr [bx + 0x3b2c]                 
    3432  push word ptr [bx + 0x3b32]                 
    3436  push word ptr [bp + 0x24]                   
    3439  call sub_1B84                               
    343C  mov sp, bp                                  
    343E  mov word ptr [bp + 0xc], ax                 
    3441  call sub_8A32                               
    3444  mov ax, word ptr [bp + 0xc]                 
    3447  and ax, 0x3f00                              
    344A  je L_346D                                   
    344C  mov ax, word ptr [bp + 0x24]                
    344F  mov bx, 0x28                                
    3452  imul bx                                     
    3454  mov bx, ax                                  
    3456  inc word ptr [bx + 0x3b2e]                  
    345A  push word ptr [bp + 0xc]                    
    345D  push word ptr [bp + 0x24]                   
    3460  call sub_3795                               
    3463  mov sp, bp                                  
    3465  push word ptr [bp + 0xc]                    
    3468  call sub_3767                               
    346B  mov sp, bp                                  
L_346D:
    346D  mov ax, word ptr [bp + 0xc]                 
    3470  and ax, 0xfe                                
    3473  mov word ptr [bp], ax                       
    3476  call sub_4774                               
    3479  mov bx, word ptr [bp]                       
    347C  and bx, ax                                  
    347E  jne L_3483                                  
    3480  jmp L_351C                                  
L_3483:
    3483  mov ax, word ptr [bp + 0x24]                
    3486  mov bx, 0x28                                
    3489  imul bx                                     
    348B  mov bx, ax                                  
    348D  inc word ptr [bx + 0x3b2e]                  
    3491  xor cx, cx                                  
    3493  cmp word ptr [bx + 0x3b2a], 4               
    3498  mov word ptr [bp], ax                       
    349B  mov word ptr [0x3c0c], cx                   
    349F  je L_34A8                                   
    34A1  cmp word ptr [bx + 0x3b2a], 0               
    34A6  jne L_34D1                                  
L_34A8:
    34A8  mov ax, word ptr [bp + 0x24]                
    34AB  mov bx, 0x28                                
    34AE  imul bx                                     
    34B0  mov bx, ax                                  
    34B2  push word ptr [bp + 0xc]                    
    34B5  push word ptr [bx + 0x3b2a]                 
    34B9  call sub_466C                               
    34BC  mov sp, bp                                  
    34BE  mov word ptr [bp + 0xe], ax                 
    34C1  mov ax, word ptr [bp + 0x24]                
    34C4  mov bx, 0x28                                
    34C7  imul bx                                     
    34C9  mov bx, ax                                  
    34CB  inc word ptr [bx + 0x3b2e]                  
    34CF  jmp L_34E2                                  
L_34D1:
    34D1  push word ptr [bp + 0xc]                    
    34D4  call sub_46B2                               
    34D7  mov sp, bp                                  
    34D9  test ax, ax                                 
    34DB  jne L_34E2                                  
    34DD  mov word ptr [bp + 0xe], 0                  
L_34E2:
    34E2  cmp word ptr [0x3c0c], 0                    
    34E7  je L_34F9                                   
    34E9  mov ax, word ptr [bp + 0x24]                
    34EC  mov bx, 0x28                                
    34EF  imul bx                                     
    34F1  mov bx, ax                                  
    34F3  mov word ptr [bx + 0x3b2e], 0               
L_34F9:
    34F9  mov ax, word ptr [bp + 0x24]                
    34FC  mov bx, 0x28                                
    34FF  imul bx                                     
    3501  mov bx, ax                                  
    3503  cmp word ptr [bx + 0x3b32], 0               
    3508  mov word ptr [bp], ax                       
    350B  jne L_351C                                  
    350D  cmp word ptr [bx + 0x3b34], 1               
    3512  jle L_351C                                  
    3514  push word ptr [bp + 0xc]                    
    3517  call sub_47B5                               
    351A  mov sp, bp                                  
L_351C:
    351C  mov ax, word ptr [bp + 0x24]                
    351F  mov bx, 0x28                                
    3522  imul bx                                     
    3524  mov bx, ax                                  
    3526  cmp word ptr [bx + 0x3b32], 1               
    352B  jne L_354A                                  
    352D  mov ax, word ptr [bp + 0xc]                 
    3530  and ax, 0x3f00                              
    3533  je L_354A                                   
    3535  call sub_5660                               
    3538  test ax, ax                                 
    353A  je L_354A                                   
    353C  mov ax, word ptr [bp + 0x24]                
    353F  mov bx, 0x28                                
    3542  imul bx                                     
    3544  mov bx, ax                                  
    3546  inc word ptr [bx + 0x3b34]                  
L_354A:
    354A  cmp word ptr [bp + 0xe], 0                  
    354E  je L_3553                                   
    3550  jmp L_35E7                                  
L_3553:
    3553  mov ax, word ptr [bp + 0x24]                
    3556  mov bx, 0x28                                
    3559  imul bx                                     
    355B  mov bx, ax                                  
    355D  mov cx, word ptr [bp + 0x10]                
    3560  mov word ptr [bx + 0x3b1e], cx              
    3564  mov cx, word ptr [bp + 0x12]                
    3567  mov word ptr [bx + 0x3b20], cx              
    356B  push word ptr [bx + 0x3b20]                 
    356F  push word ptr [bx + 0x3b1e]                 
    3573  push word ptr [bx + 0x3b2c]                 
    3577  push word ptr [bx + 0x3b32]                 
    357B  push word ptr [bp + 0x24]                   
    357E  call sub_1B84                               
    3581  mov sp, bp                                  
    3583  call sub_8A32                               
    3586  mov ax, word ptr [bp + 0x24]                
    3589  mov bx, 0x28                                
    358C  imul bx                                     
    358E  mov bx, ax                                  
    3590  cmp word ptr [bx + 0x3b32], 1               
    3595  mov word ptr [bp], ax                       
    3598  jne L_359E                                  
    359A  inc word ptr [bx + 0x3b34]                  
L_359E:
    359E  mov ax, word ptr [bp + 0x24]                
    35A1  mov bx, 0x28                                
    35A4  imul bx                                     
    35A6  mov bx, ax                                  
    35A8  cmp word ptr [bx + 0x3b2a], 2               
    35AD  mov word ptr [bp], ax                       
    35B0  je L_35B9                                   
    35B2  cmp word ptr [bx + 0x3b2a], 6               
    35B7  jne L_35E7                                  
L_35B9:
    35B9  mov ax, word ptr [bp + 0x24]                
    35BC  mov bx, 0x28                                
    35BF  imul bx                                     
    35C1  mov bx, ax                                  
    35C3  cmp word ptr [bx + 0x3b32], 1               
    35C8  jne L_35E7                                  
    35CA  mov ax, word ptr [bp + 0x24]                
    35CD  mov bx, 0x28                                
    35D0  imul bx                                     
    35D2  mov bx, ax                                  
    35D4  push word ptr [bx + 0x3b2a]                 
    35D8  mov word ptr [bp + 2], bx                   
    35DB  call sub_55BD                               
    35DE  mov sp, bp                                  
    35E0  mov si, word ptr [bp + 2]                   
    35E3  mov word ptr [si + 0x3b2a], ax              
L_35E7:
    35E7  mov ax, word ptr [bp + 0xc]                 
    35EA  and ax, 1                                   
    35ED  je L_3619                                   
    35EF  call sub_5660                               
    35F2  test ax, ax                                 
    35F4  je L_3619                                   
    35F6  call sub_55B5                               
    35F9  test ax, ax                                 
    35FB  je L_360D                                   
    35FD  push word ptr [bp + 0x24]                   
    3600  call sub_39A9                               
    3603  mov sp, bp                                  
    3605  call sub_5598                               
    3608  call sub_7891                               
    360B  jmp L_3619                                  
L_360D:
    360D  xor ax, ax                                  
    360F  push ax                                     
    3610  mov ax, 3                                   
    3613  push ax                                     
    3614  call sub_5668                               
    3617  mov sp, bp                                  
L_3619:
    3619  mov ax, word ptr [bp + 0x24]                
    361C  mov bx, 0x28                                
    361F  imul bx                                     
    3621  mov bx, ax                                  
    3623  mov cx, word ptr [bx + 0x3b1e]              
    3627  sub cx, 0xc                                 
    362A  mov word ptr [bp], ax                       
    362D  mov ax, cx                                  
    362F  mov word ptr [bp + 2], bx                   
    3632  mov bx, 0x14                                
    3635  cdq                                         
    3636  idiv bx                                     
    3638  mov bx, word ptr [bp + 2]                   
    363B  mov word ptr [bx + 0x3b22], ax              
    363F  mov bx, word ptr [bp]                       
    3642  mov ax, word ptr [bx + 0x3b20]              
    3646  sub ax, 0x12                                
    3649  mov cx, 0x12                                
    364C  cdq                                         
    364D  idiv cx                                     
    364F  mov word ptr [bx + 0x3b24], ax              
    3653  mov ax, word ptr [bx + 0x3b1e]              
    3657  sub ax, 0xc                                 
    365A  mov cx, 0x14                                
    365D  cdq                                         
    365E  idiv cx                                     
    3660  mov word ptr [bx + 0x3b26], dx              
    3664  mov cx, word ptr [bx + 0x3b20]              
    3668  sub cx, 0x12                                
    366B  mov ax, cx                                  
    366D  mov word ptr [bp + 2], bx                   
    3670  mov bx, 0x12                                
    3673  cdq                                         
    3674  idiv bx                                     
    3676  mov bx, word ptr [bp + 2]                   
    3679  mov word ptr [bx + 0x3b28], dx              
    367D  add sp, 0x20                                
    3680  pop bp                                      
    3681  ret                                         

;----------------------------------------------------------------------------
sub_3682:
    3682  push bp                                     
    3683  sub sp, 0xc                                 
    3686  mov bp, sp                                  
    3688  mov ax, word ptr [bp + 0x10]                
    368B  mov bx, 0x28                                
    368E  imul bx                                     
    3690  mov bx, ax                                  
    3692  mov ax, word ptr [bx + 0x3b36]              
    3696  jmp L_3755                                  
L_3699:
    3699  mov ax, word ptr [bp + 0x10]                
    369C  mov bx, 0x28                                
    369F  imul bx                                     
    36A1  mov bx, ax                                  
    36A3  push word ptr [bx + 0x3b38]                 
    36A7  call sub_4730                               
    36AA  mov sp, bp                                  
    36AC  mov word ptr [bp + 2], ax                   
    36AF  mov ax, word ptr [bp + 0x10]                
    36B2  mov bx, 0x28                                
    36B5  imul bx                                     
    36B7  mov bx, ax                                  
    36B9  mov cx, word ptr [bp + 2]                   
    36BC  add cx, 6                                   
    36BF  cmp cx, word ptr [bx + 0x3b20]              
    36C3  mov word ptr [bp + 4], ax                   
    36C6  jle L_36DB                                  
    36C8  push word ptr [bx + 0x3b38]                 
    36CC  mov word ptr [bp + 6], bx                   
    36CF  call sub_4730                               
    36D2  mov sp, bp                                  
    36D4  mov si, word ptr [bp + 6]                   
    36D7  mov word ptr [si + 0x3b20], ax              
L_36DB:
    36DB  mov ax, word ptr [bp + 0x10]                
    36DE  mov bx, 0x28                                
    36E1  imul bx                                     
    36E3  mov bx, ax                                  
    36E5  push word ptr [bx + 0x3b20]                 
    36E9  push word ptr [bx + 0x3b1e]                 
    36ED  push word ptr [bx + 0x3b2c]                 
    36F1  push word ptr [bx + 0x3b32]                 
    36F5  push word ptr [bp + 0x10]                   
    36F8  call sub_1DDB                               
    36FB  mov sp, bp                                  
    36FD  call sub_8A32                               
    3700  mov ax, word ptr [bp + 0x10]                
    3703  mov bx, 0x28                                
    3706  imul bx                                     
    3708  mov bx, ax                                  
    370A  push word ptr [bx + 0x3b38]                 
    370E  call sub_4749                               
    3711  mov sp, bp                                  
    3713  inc ax                                      
    3714  jne L_3762                                  
    3716  mov ax, word ptr [bp + 0x10]                
    3719  mov bx, 0x28                                
    371C  imul bx                                     
    371E  mov bx, ax                                  
    3720  mov word ptr [bx + 0x3b3a], 1               
    3726  mov word ptr [bx + 0x3b36], 4               
    372C  jmp L_3762                                  
L_372E:
    372E  mov ax, word ptr [bp + 0x10]                
    3731  mov bx, 0x28                                
    3734  imul bx                                     
    3736  mov bx, ax                                  
    3738  mov word ptr [bp], ax                       
    373B  cmp word ptr [bx + 0x3b3a], 0               
    3740  je L_3748                                   
    3742  dec word ptr [bx + 0x3b3a]                  
    3746  jmp L_3762                                  
L_3748:
    3748  push word ptr [bp + 0x10]                   
    374B  call sub_39A9                               
    374E  mov sp, bp                                  
    3750  call sub_689F                               
    3753  jmp L_3762                                  
L_3755:
    3755  cmp ax, 4                                   
    3758  je L_372E                                   
    375A  cmp ax, 1                                   
    375D  jne L_3762                                  
    375F  jmp L_3699                                  
L_3762:
    3762  add sp, 0xc                                 
    3765  pop bp                                      
    3766  ret                                         

;----------------------------------------------------------------------------
sub_3767:
    3767  push bp                                     
    3768  sub sp, 6                                   
    376B  mov bp, sp                                  
    376D  mov word ptr [bp + 4], 0x100                
    3772  mov word ptr [bp + 2], 0                    
L_3777:
    3777  cmp word ptr [bp + 2], 6                    
    377B  jge L_3790                                  
    377D  mov ax, word ptr [bp + 0xa]                 
    3780  and ax, word ptr [bp + 4]                   
    3783  je L_3788                                   
    3785  call sub_8A32                               
L_3788:
    3788  shl word ptr [bp + 4], 1                    
    378B  inc word ptr [bp + 2]                       
    378E  jmp L_3777                                  
L_3790:
    3790  add sp, 6                                   
    3793  pop bp                                      
    3794  ret                                         

;----------------------------------------------------------------------------
sub_3795:
    3795  push bp                                     
    3796  sub sp, 0xc                                 
    3799  mov bp, sp                                  
    379B  mov word ptr [bp + 0xa], 0x100              
    37A0  mov word ptr [bp + 8], 0                    
L_37A5:
    37A5  mov ax, word ptr [bp + 8]                   
    37A8  cmp ax, 6                                   
    37AB  jge L_3810                                  
    37AD  mov bx, word ptr [bp + 0x12]                
    37B0  and bx, word ptr [bp + 0xa]                 
    37B3  je L_3808                                   
    37B5  mov ax, word ptr [bp + 0x10]                
    37B8  mov bx, 0x28                                
    37BB  imul bx                                     
    37BD  mov bx, ax                                  
    37BF  mov ax, word ptr [bp + 8]                   
    37C2  mov cx, 0x28                                
    37C5  imul cx                                     
    37C7  mov si, ax                                  
    37C9  mov cx, word ptr [bx + 0x3b2a]              
    37CD  cmp cx, word ptr [si + 0x3b2a]              
    37D1  mov word ptr [bp + 2], ax                   
    37D4  jne L_3808                                  
    37D6  cmp word ptr [si + 0x3b3c], 0               
    37DB  jne L_3808                                  
    37DD  mov ax, word ptr [bp + 0x10]                
    37E0  mov bx, 0x28                                
    37E3  imul bx                                     
    37E5  mov si, ax                                  
    37E7  cmp word ptr [si + 0x3b3c], 0               
    37EC  jne L_3808                                  
    37EE  mov ax, word ptr [bp + 8]                   
    37F1  imul bx                                     
    37F3  mov si, ax                                  
    37F5  push word ptr [si + 0x3b2a]                 
    37F9  mov word ptr [bp + 2], si                   
    37FC  call sub_55BD                               
    37FF  mov sp, bp                                  
    3801  mov si, word ptr [bp + 2]                   
    3804  mov word ptr [si + 0x3b2a], ax              
L_3808:
    3808  shl word ptr [bp + 0xa], 1                  
    380B  inc word ptr [bp + 8]                       
    380E  jmp L_37A5                                  
L_3810:
    3810  add sp, 0xc                                 
    3813  pop bp                                      
    3814  ret                                         

;----------------------------------------------------------------------------
sub_3815:
    3815  push bp                                     
    3816  sub sp, 6                                   
    3819  mov bp, sp                                  
    381B  mov word ptr [bp + 4], 0                    
    3820  mov ax, word ptr [bp + 0xa]                 
    3823  jmp L_394C                                  
L_3826:
    3826  mov ax, word ptr [bp + 0xc]                 
    3829  cmp ax, 0xe                                 
    382C  jl L_3831                                   
    382E  jmp L_395A                                  
L_3831:
    3831  inc ax                                      
    3832  push word ptr [bp + 0xe]                    
    3835  push ax                                     
    3836  call sub_7207                               
    3839  mov sp, bp                                  
    383B  and ax, 0x2000                              
    383E  je L_3843                                   
    3840  jmp L_395A                                  
L_3843:
    3843  mov ax, word ptr [bp + 0xc]                 
    3846  inc ax                                      
    3847  push word ptr [bp + 0xe]                    
    384A  push ax                                     
    384B  call sub_7207                               
    384E  mov sp, bp                                  
    3850  and ax, 1                                   
    3853  je L_3868                                   
    3855  push word ptr [bp + 0xe]                    
    3858  push word ptr [bp + 0xc]                    
    385B  call sub_7207                               
    385E  mov sp, bp                                  
    3860  and ax, 0x10                                
    3863  je L_3868                                   
    3865  jmp L_395A                                  
L_3868:
    3868  mov word ptr [bp + 4], 1                    
    386D  jmp L_395A                                  
L_3870:
    3870  mov ax, word ptr [bp + 0xc]                 
    3873  test ax, ax                                 
    3875  jg L_387A                                   
    3877  jmp L_395A                                  
L_387A:
    387A  dec ax                                      
    387B  push word ptr [bp + 0xe]                    
    387E  push ax                                     
    387F  call sub_7207                               
    3882  mov sp, bp                                  
    3884  and ax, 0x2000                              
    3887  je L_388C                                   
    3889  jmp L_395A                                  
L_388C:
    388C  mov ax, word ptr [bp + 0xc]                 
    388F  dec ax                                      
    3890  push word ptr [bp + 0xe]                    
    3893  push ax                                     
    3894  call sub_7207                               
    3897  mov sp, bp                                  
    3899  and ax, 0x10                                
    389C  je L_38B1                                   
    389E  push word ptr [bp + 0xe]                    
    38A1  push word ptr [bp + 0xc]                    
    38A4  call sub_7207                               
    38A7  mov sp, bp                                  
    38A9  and ax, 1                                   
    38AC  je L_38B1                                   
    38AE  jmp L_395A                                  
L_38B1:
    38B1  mov word ptr [bp + 4], 1                    
    38B6  jmp L_395A                                  
L_38B9:
    38B9  mov ax, word ptr [bp + 0xe]                 
    38BC  test ax, ax                                 
    38BE  jg L_38C3                                   
    38C0  jmp L_395A                                  
L_38C3:
    38C3  dec ax                                      
    38C4  push ax                                     
    38C5  push word ptr [bp + 0xc]                    
    38C8  call sub_7207                               
    38CB  mov sp, bp                                  
    38CD  and ax, 0x2000                              
    38D0  je L_38D5                                   
    38D2  jmp L_395A                                  
L_38D5:
    38D5  mov ax, word ptr [bp + 0xe]                 
    38D8  dec ax                                      
    38D9  push ax                                     
    38DA  push word ptr [bp + 0xc]                    
    38DD  call sub_7207                               
    38E0  mov sp, bp                                  
    38E2  and ax, 0x800                               
    38E5  je L_38F7                                   
    38E7  push word ptr [bp + 0xe]                    
    38EA  push word ptr [bp + 0xc]                    
    38ED  call sub_7207                               
    38F0  mov sp, bp                                  
    38F2  and ax, 0x40                                
    38F5  jne L_395A                                  
L_38F7:
    38F7  mov word ptr [bp + 4], 1                    
    38FC  jmp L_395A                                  
L_38FE:
    38FE  mov ax, word ptr [bp + 0xe]                 
    3901  cmp ax, 9                                   
    3904  jge L_395A                                  
    3906  inc ax                                      
    3907  push ax                                     
    3908  push word ptr [bp + 0xc]                    
    390B  call sub_7207                               
    390E  mov sp, bp                                  
    3910  and ax, 0x2000                              
    3913  jne L_395A                                  
    3915  mov ax, word ptr [bp + 0xe]                 
    3918  inc ax                                      
    3919  push ax                                     
    391A  push word ptr [bp + 0xc]                    
    391D  call sub_7207                               
    3920  mov sp, bp                                  
    3922  and ax, 0x40                                
    3925  je L_3937                                   
    3927  push word ptr [bp + 0xe]                    
    392A  push word ptr [bp + 0xc]                    
    392D  call sub_7207                               
    3930  mov sp, bp                                  
    3932  and ax, 0x800                               
    3935  jne L_395A                                  
L_3937:
    3937  mov word ptr [bp + 4], 1                    
    393C  jmp L_395A                                  
          ; jump table (switch at 3955, values 0..6, default L_395A)
          ;   case 0 -> L_3826
          ;   case 1 -> L_395A
          ;   case 2 -> L_38B9
          ;   case 3 -> L_395A
          ;   case 4 -> L_3870
          ;   case 5 -> L_395A
          ;   case 6 -> L_38FE
L_394C:
    394C  mov si, ax                                  
    394E  cmp si, 7                                   
    3951  jae L_395A                                  
    3953  shl si, 1                                   
    3955  jmp word ptr cs:[si + 0x393e]               
L_395A:
    395A  mov ax, word ptr [bp + 4]                   
    395D  add sp, 6                                   
    3960  pop bp                                      
    3961  ret                                         

;----------------------------------------------------------------------------
sub_3962:
    3962  push bp                                     
    3963  sub sp, 6                                   
    3966  mov bp, sp                                  
    3968  mov word ptr [bp + 4], 0                    
L_396D:
    396D  mov ax, word ptr [bp + 4]                   
    3970  cmp ax, 6                                   
    3973  jge L_39A4                                  
    3975  mov bx, 0x28                                
    3978  imul bx                                     
    397A  mov bx, ax                                  
    397C  mov cx, word ptr [bx + 0x3b22]              
    3980  cmp cx, word ptr [bp + 0xa]                 
    3983  mov word ptr [bp], ax                       
    3986  jne L_399F                                  
    3988  cmp word ptr [bx + 0x3b2a], 2               
    398D  jne L_399F                                  
    398F  mov ax, word ptr [bp + 4]                   
    3992  mov bx, 0x28                                
    3995  imul bx                                     
    3997  mov bx, ax                                  
    3999  mov word ptr [bx + 0x3b2a], 6               
L_399F:
    399F  inc word ptr [bp + 4]                       
    39A2  jmp L_396D                                  
L_39A4:
    39A4  add sp, 6                                   
    39A7  pop bp                                      
    39A8  ret                                         

;----------------------------------------------------------------------------
sub_39A9:
    39A9  push bp                                     
    39AA  sub sp, 4                                   
    39AD  mov bp, sp                                  
    39AF  mov ax, 0x28                                
    39B2  imul word ptr [bp + 8]                      
    39B5  mov si, ax                                  
    39B7  mov word ptr [bp], ax                       
    39BA  cmp word ptr [si + 0x3b1c], 0               
    39BF  je L_39E2                                   
    39C1  xor bx, bx                                  
    39C3  mov word ptr [si + 0x3b1c], bx              
    39C7  mov word ptr [si + 0x3b30], bx              
    39CB  mov ax, word ptr [bp + 8]                   
    39CE  add ax, 8                                   
    39D1  push ax                                     
    39D2  call sub_07D3                               
    39D5  mov sp, bp                                  
    39D7  call sub_55B5                               
    39DA  test ax, ax                                 
    39DC  je L_39E2                                   
    39DE  inc word ptr [0x3c10]                       
L_39E2:
    39E2  add sp, 4                                   
    39E5  pop bp                                      
    39E6  ret                                         

;----------------------------------------------------------------------------
sub_39E7:
    39E7  push bp                                     
    39E8  sub sp, 8                                   
    39EB  mov bp, sp                                  
    39ED  mov word ptr [bp + 6], 0x100                
    39F2  mov word ptr [bp + 4], 0                    
L_39F7:
    39F7  mov ax, word ptr [bp + 4]                   
    39FA  cmp ax, 6                                   
    39FD  jge L_3A3B                                  
    39FF  mov bx, word ptr [bp + 0xe]                 
    3A02  and bx, word ptr [bp + 6]                   
    3A05  je L_3A33                                   
    3A07  mov bx, 0x28                                
    3A0A  imul bx                                     
    3A0C  mov bx, ax                                  
    3A0E  push word ptr [bp + 0xc]                    
    3A11  mov word ptr [bp], bx                       
    3A14  call sub_4730                               
    3A17  mov sp, bp                                  
    3A19  mov si, word ptr [bp]                       
    3A1C  mov bx, word ptr [si + 0x3b20]              
    3A20  cmp bx, ax                                  
    3A22  jl L_3A33                                   
    3A24  push word ptr [bp + 0xc]                    
    3A27  mov ax, 1                                   
    3A2A  push ax                                     
    3A2B  push word ptr [bp + 4]                      
    3A2E  call sub_3A7C                               
    3A31  mov sp, bp                                  
L_3A33:
    3A33  shl word ptr [bp + 6], 1                    
    3A36  inc word ptr [bp + 4]                       
    3A39  jmp L_39F7                                  
L_3A3B:
    3A3B  add sp, 8                                   
    3A3E  pop bp                                      
    3A3F  ret                                         

;----------------------------------------------------------------------------
sub_3A40:
    3A40  push bp                                     
    3A41  sub sp, 8                                   
    3A44  mov bp, sp                                  
    3A46  xor ax, ax                                  
    3A48  mov word ptr [bp + 4], 0x100                
    3A4D  mov word ptr [bp + 2], ax                   
    3A50  mov word ptr [bp + 6], ax                   
L_3A53:
    3A53  cmp word ptr [bp + 2], 6                    
    3A57  jge L_3A74                                  
    3A59  mov ax, word ptr [bp + 0xc]                 
    3A5C  and ax, word ptr [bp + 4]                   
    3A5F  je L_3A6C                                   
    3A61  push word ptr [bp + 2]                      
    3A64  call sub_39A9                               
    3A67  mov sp, bp                                  
    3A69  inc word ptr [bp + 6]                       
L_3A6C:
    3A6C  shl word ptr [bp + 4], 1                    
    3A6F  inc word ptr [bp + 2]                       
    3A72  jmp L_3A53                                  
L_3A74:
    3A74  mov ax, word ptr [bp + 6]                   
    3A77  add sp, 8                                   
    3A7A  pop bp                                      
    3A7B  ret                                         

;----------------------------------------------------------------------------
sub_3A7C:
    3A7C  push bp                                     
    3A7D  sub sp, 4                                   
    3A80  mov bp, sp                                  
    3A82  mov ax, word ptr [bp + 8]                   
    3A85  mov bx, 0x28                                
    3A88  imul bx                                     
    3A8A  mov bx, ax                                  
    3A8C  mov word ptr [bx + 0x3b30], 0               
    3A92  mov cx, word ptr [bp + 0xa]                 
    3A95  mov word ptr [bx + 0x3b36], cx              
    3A99  mov ax, word ptr [bp + 0xc]                 
    3A9C  mov word ptr [bx + 0x3b38], ax              
    3AA0  add sp, 4                                   
    3AA3  pop bp                                      
    3AA4  ret                                         

;----------------------------------------------------------------------------
sub_3AA5:
    3AA5  push bp                                     
    3AA6  sub sp, 2                                   
    3AA9  mov bp, sp                                  
    3AAB  call sub_3ABB                               
    3AAE  add ax, word ptr [0x3c10]                   
    3AB2  sub ax, word ptr [0x3c0e]                   
    3AB6  add sp, 2                                   
    3AB9  pop bp                                      
    3ABA  ret                                         

;----------------------------------------------------------------------------
sub_3ABB:
    3ABB  push bp                                     
    3ABC  sub sp, 6                                   
    3ABF  mov bp, sp                                  
    3AC1  xor ax, ax                                  
    3AC3  mov word ptr [bp + 2], ax                   
    3AC6  mov word ptr [bp + 4], ax                   
L_3AC9:
    3AC9  mov ax, word ptr [bp + 2]                   
    3ACC  cmp ax, 6                                   
    3ACF  jge L_3AE7                                  
    3AD1  mov bx, 0x28                                
    3AD4  imul bx                                     
    3AD6  mov bx, ax                                  
    3AD8  cmp word ptr [bx + 0x3b1c], 0               
    3ADD  je L_3AE2                                   
    3ADF  inc word ptr [bp + 4]                       
L_3AE2:
    3AE2  inc word ptr [bp + 2]                       
    3AE5  jmp L_3AC9                                  
L_3AE7:
    3AE7  mov ax, word ptr [bp + 4]                   
    3AEA  add sp, 6                                   
    3AED  pop bp                                      
    3AEE  ret                                         

;----------------------------------------------------------------------------
sub_3AEF:
    3AEF  push bp                                     
    3AF0  sub sp, 4                                   
    3AF3  mov bp, sp                                  
    3AF5  cmp word ptr [bp + 8], 6                    
    3AF9  jle L_3B00                                  
    3AFB  mov word ptr [bp + 8], 6                    
L_3B00:
    3B00  mov word ptr [bp + 2], 0                    
L_3B05:
    3B05  mov ax, word ptr [bp + 2]                   
    3B08  cmp ax, word ptr [bp + 8]                   
    3B0B  jge L_3B21                                  
    3B0D  test ax, ax                                 
    3B0F  je L_3B1C                                   
    3B11  mov bx, 0x28                                
    3B14  imul bx                                     
    3B16  mov bx, ax                                  
    3B18  inc word ptr [bx + 0x3b2e]                  
L_3B1C:
    3B1C  inc word ptr [bp + 2]                       
    3B1F  jmp L_3B05                                  
L_3B21:
    3B21  add sp, 4                                   
    3B24  pop bp                                      
    3B25  ret                                         

;----------------------------------------------------------------------------
sub_3B26:
    3B26  push bp                                     
    3B27  mov bp, sp                                  
    3B29  mov word ptr [0x3c0c], 1                    
    3B2F  pop bp                                      
    3B30  ret                                         

;----------------------------------------------------------------------------
sub_3B31:
    3B31  push bp                                     
    3B32  sub sp, 0x16                                
    3B35  mov bp, sp                                  
    3B37  mov word ptr [0x3fda], 0                    
    3B3D  call sub_8A8D                               
    3B40  mov bx, 0xa                                 
    3B43  imul bx                                     
    3B45  mov bx, 0x96                                
    3B48  sub bx, ax                                  
    3B4A  mov word ptr [bp + 0xa], 1                  
    3B4F  mov word ptr [0x3fdc], bx                   
L_3B53:
    3B53  mov ax, word ptr [bp + 0xa]                 
    3B56  cmp ax, 8                                   
    3B59  jge L_3B6D                                  
    3B5B  mov bx, 0x28                                
    3B5E  imul bx                                     
    3B60  mov bx, ax                                  
    3B62  mov word ptr [bx + 0x3eae], 0               
    3B68  inc word ptr [bp + 0xa]                     
    3B6B  jmp L_3B53                                  
L_3B6D:
    3B6D  mov word ptr [bp + 0xa], 1                  
    3B72  mov word ptr [bp + 0x10], 0                 
L_3B77:
    3B77  cmp word ptr [bp + 0x10], 0xf               
    3B7B  jl L_3B80                                   
    3B7D  jmp L_3C25                                  
L_3B80:
    3B80  mov word ptr [bp + 0x12], 0                 
L_3B85:
    3B85  cmp word ptr [bp + 0x12], 0xa               
    3B89  jl L_3B8E                                   
    3B8B  jmp L_3C1F                                  
L_3B8E:
    3B8E  call sub_8A65                               
    3B91  push ax                                     
    3B92  push word ptr [bp + 0x12]                   
    3B95  push word ptr [bp + 0x10]                   
    3B98  call sub_8001                               
    3B9B  mov sp, bp                                  
    3B9D  cmp ax, 0x42                                
    3BA0  jne L_3C19                                  
    3BA2  cmp word ptr [bp + 0xa], 8                  
    3BA6  jge L_3C19                                  
    3BA8  mov ax, 0x28                                
    3BAB  imul word ptr [bp + 0xa]                    
    3BAE  mov si, ax                                  
    3BB0  mov bx, 1                                   
    3BB3  mov word ptr [si + 0x3eae], bx              
    3BB7  xor bx, bx                                  
    3BB9  mov word ptr [si + 0x3eb0], bx              
    3BBD  mov word ptr [si + 0x3eb2], bx              
    3BC1  mov word ptr [si + 0x3ea6], 0xffff          
    3BC7  mov word ptr [si + 0x3ea8], bx              
    3BCB  mov word ptr [si + 0x3eaa], 0xf             
    3BD1  mov bx, 1                                   
    3BD4  mov word ptr [si + 0x3eac], bx              
    3BD8  mov word ptr [bp], ax                       
    3BDB  mov ax, 0x14                                
    3BDE  imul word ptr [bp + 0x10]                   
    3BE1  add ax, 0xc                                 
    3BE4  mov word ptr [bp + 0xc], ax                 
    3BE7  mov ax, 0x12                                
    3BEA  imul word ptr [bp + 0x12]                   
    3BED  add ax, 0x12                                
    3BF0  mov bx, word ptr [bp + 0xc]                 
    3BF3  mov word ptr [si + 0x3e9a], bx              
    3BF7  mov word ptr [si + 0x3e9c], ax              
    3BFB  mov bx, word ptr [bp + 0x10]                
    3BFE  mov word ptr [si + 0x3e9e], bx              
    3C02  mov bx, word ptr [bp + 0x12]                
    3C05  mov word ptr [si + 0x3ea0], bx              
    3C09  xor bx, bx                                  
    3C0B  mov word ptr [si + 0x3ea2], bx              
    3C0F  mov word ptr [si + 0x3ea4], bx              
    3C13  inc word ptr [bp + 0xa]                     
    3C16  mov word ptr [bp + 0xe], ax                 
L_3C19:
    3C19  inc word ptr [bp + 0x12]                    
    3C1C  jmp L_3B85                                  
L_3C1F:
    3C1F  inc word ptr [bp + 0x10]                    
    3C22  jmp L_3B77                                  
L_3C25:
    3C25  mov word ptr [bp + 0xa], 1                  
L_3C2A:
    3C2A  cmp word ptr [bp + 0xa], 8                  
    3C2E  jge L_3C8E                                  
    3C30  mov word ptr [bp + 0x14], 0                 
L_3C35:
    3C35  cmp word ptr [bp + 0x14], 0x14              
    3C39  jge L_3C89                                  
    3C3B  call sub_8B45                               
    3C3E  test ax, ax                                 
    3C40  jne L_3C64                                  
    3C42  mov ax, word ptr [bp + 0xa]                 
    3C45  mov bx, 0x28                                
    3C48  imul bx                                     
    3C4A  mov bx, ax                                  
    3C4C  mov cx, word ptr [bp + 0x14]                
    3C4F  shl cx, 1                                   
    3C51  mov word ptr [bp], bx                       
    3C54  add bx, cx                                  
    3C56  mov si, ax                                  
    3C58  add si, cx                                  
    3C5A  mov ax, word ptr [si + 0x3e9a]              
    3C5E  mov word ptr [bx + 0x3c1a], ax              
    3C62  jmp L_3C84                                  
L_3C64:
    3C64  mov ax, word ptr [bp + 0xa]                 
    3C67  mov bx, 0x28                                
    3C6A  imul bx                                     
    3C6C  mov bx, ax                                  
    3C6E  mov cx, word ptr [bp + 0x14]                
    3C71  shl cx, 1                                   
    3C73  mov word ptr [bp], bx                       
    3C76  add bx, cx                                  
    3C78  mov si, ax                                  
    3C7A  add si, cx                                  
    3C7C  mov ax, word ptr [si + 0x3e9a]              
    3C80  mov word ptr [bx + 0x3d5a], ax              
L_3C84:
    3C84  inc word ptr [bp + 0x14]                    
    3C87  jmp L_3C35                                  
L_3C89:
    3C89  inc word ptr [bp + 0xa]                     
    3C8C  jmp L_3C2A                                  
L_3C8E:
    3C8E  add sp, 0x16                                
    3C91  pop bp                                      
    3C92  ret                                         

;----------------------------------------------------------------------------
sub_3C93:
    3C93  push bp                                     
    3C94  sub sp, 0xe                                 
    3C97  mov bp, sp                                  
    3C99  mov word ptr [bp + 0xa], 1                  
L_3C9E:
    3C9E  cmp word ptr [bp + 0xa], 8                  
    3CA2  jl L_3CA7                                   
    3CA4  jmp L_3D2A                                  
L_3CA7:
    3CA7  mov word ptr [bp + 0xc], 0                  
L_3CAC:
    3CAC  cmp word ptr [bp + 0xc], 0x14               
    3CB0  jge L_3D00                                  
    3CB2  call sub_8B45                               
    3CB5  test ax, ax                                 
    3CB7  jne L_3CDB                                  
    3CB9  mov ax, word ptr [bp + 0xa]                 
    3CBC  mov bx, 0x28                                
    3CBF  imul bx                                     
    3CC1  mov bx, ax                                  
    3CC3  mov cx, word ptr [bp + 0xc]                 
    3CC6  shl cx, 1                                   
    3CC8  mov word ptr [bp], bx                       
    3CCB  add bx, cx                                  
    3CCD  mov si, ax                                  
    3CCF  add si, cx                                  
    3CD1  mov ax, word ptr [si + 0x3c1a]              
    3CD5  mov word ptr [bx + 0x3e9a], ax              
    3CD9  jmp L_3CFB                                  
L_3CDB:
    3CDB  mov ax, word ptr [bp + 0xa]                 
    3CDE  mov bx, 0x28                                
    3CE1  imul bx                                     
    3CE3  mov bx, ax                                  
    3CE5  mov cx, word ptr [bp + 0xc]                 
    3CE8  shl cx, 1                                   
    3CEA  mov word ptr [bp], bx                       
    3CED  add bx, cx                                  
    3CEF  mov si, ax                                  
    3CF1  add si, cx                                  
    3CF3  mov ax, word ptr [si + 0x3d5a]              
    3CF7  mov word ptr [bx + 0x3e9a], ax              
L_3CFB:
    3CFB  inc word ptr [bp + 0xc]                     
    3CFE  jmp L_3CAC                                  
L_3D00:
    3D00  mov ax, word ptr [bp + 0xa]                 
    3D03  mov bx, 0x28                                
    3D06  imul bx                                     
    3D08  mov bx, ax                                  
    3D0A  mov word ptr [bp], ax                       
    3D0D  cmp word ptr [bx + 0x3eae], 0               
    3D12  je L_3D24                                   
    3D14  push word ptr [bx + 0x3e9c]                 
    3D18  push word ptr [bx + 0x3e9a]                 
    3D1C  push word ptr [bp + 0xa]                    
    3D1F  call sub_07B1                               
    3D22  mov sp, bp                                  
L_3D24:
    3D24  inc word ptr [bp + 0xa]                     
    3D27  jmp L_3C9E                                  
L_3D2A:
    3D2A  add sp, 0xe                                 
    3D2D  pop bp                                      
    3D2E  ret                                         

;----------------------------------------------------------------------------
sub_3D2F:
    3D2F  push bp                                     
    3D30  sub sp, 0xe                                 
    3D33  mov bp, sp                                  
    3D35  call sub_7441                               
    3D38  mov word ptr [bp + 0xa], 1                  
L_3D3D:
    3D3D  mov ax, word ptr [bp + 0xa]                 
    3D40  cmp ax, 8                                   
    3D43  jl L_3D48                                   
    3D45  jmp L_3E28                                  
L_3D48:
    3D48  mov bx, 0x28                                
    3D4B  imul bx                                     
    3D4D  mov bx, ax                                  
    3D4F  cmp word ptr [bx + 0x3e9e], 7               
    3D54  mov word ptr [bp], ax                       
    3D57  jne L_3D60                                  
    3D59  cmp word ptr [bx + 0x3ea0], 9               
    3D5E  je L_3DA7                                   
L_3D60:
    3D60  mov ax, word ptr [bp + 0xa]                 
    3D63  mov bx, 0x28                                
    3D66  imul bx                                     
    3D68  mov bx, ax                                  
    3D6A  mov word ptr [bp], ax                       
    3D6D  cmp word ptr [bx + 0x3ea2], 0               
    3D72  jne L_3DA7                                  
    3D74  cmp word ptr [bx + 0x3ea4], 0               
    3D79  jne L_3DA7                                  
    3D7B  mov ax, word ptr [bp + 0xa]                 
    3D7E  mov bx, 0x28                                
    3D81  imul bx                                     
    3D83  mov bx, ax                                  
    3D85  mov word ptr [bp], ax                       
    3D88  cmp word ptr [bx + 0x3eb0], 0               
    3D8D  jne L_3DA7                                  
    3D8F  cmp word ptr [bx + 0x3eb2], 0               
    3D94  jne L_3DA7                                  
    3D96  mov ax, word ptr [bp + 0xa]                 
    3D99  mov bx, 0x28                                
    3D9C  imul bx                                     
    3D9E  mov bx, ax                                  
    3DA0  cmp word ptr [bx + 0x3ea8], 0               
    3DA5  je L_3DC9                                   
L_3DA7:
    3DA7  mov ax, word ptr [bp + 0xa]                 
    3DAA  mov bx, 0x28                                
    3DAD  imul bx                                     
    3DAF  mov bx, ax                                  
    3DB1  mov word ptr [bp], ax                       
    3DB4  cmp word ptr [bx + 0x3eae], 0               
    3DB9  je L_3DC9                                   
    3DBB  mov word ptr [bx + 0x3eae], 0               
    3DC1  push word ptr [bp + 0xa]                    
    3DC4  call sub_07D3                               
    3DC7  mov sp, bp                                  
L_3DC9:
    3DC9  mov word ptr [bp + 0xc], 0                  
L_3DCE:
    3DCE  cmp word ptr [bp + 0xc], 0x14               
    3DD2  jge L_3E22                                  
    3DD4  call sub_8B45                               
    3DD7  test ax, ax                                 
    3DD9  jne L_3DFD                                  
    3DDB  mov ax, word ptr [bp + 0xa]                 
    3DDE  mov bx, 0x28                                
    3DE1  imul bx                                     
    3DE3  mov bx, ax                                  
    3DE5  mov cx, word ptr [bp + 0xc]                 
    3DE8  shl cx, 1                                   
    3DEA  mov word ptr [bp], bx                       
    3DED  add bx, cx                                  
    3DEF  mov si, ax                                  
    3DF1  add si, cx                                  
    3DF3  mov ax, word ptr [si + 0x3e9a]              
    3DF7  mov word ptr [bx + 0x3c1a], ax              
    3DFB  jmp L_3E1D                                  
L_3DFD:
    3DFD  mov ax, word ptr [bp + 0xa]                 
    3E00  mov bx, 0x28                                
    3E03  imul bx                                     
    3E05  mov bx, ax                                  
    3E07  mov cx, word ptr [bp + 0xc]                 
    3E0A  shl cx, 1                                   
    3E0C  mov word ptr [bp], bx                       
    3E0F  add bx, cx                                  
    3E11  mov si, ax                                  
    3E13  add si, cx                                  
    3E15  mov ax, word ptr [si + 0x3e9a]              
    3E19  mov word ptr [bx + 0x3d5a], ax              
L_3E1D:
    3E1D  inc word ptr [bp + 0xc]                     
    3E20  jmp L_3DCE                                  
L_3E22:
    3E22  inc word ptr [bp + 0xa]                     
    3E25  jmp L_3D3D                                  
L_3E28:
    3E28  add sp, 0xe                                 
    3E2B  pop bp                                      
    3E2C  ret                                         

;----------------------------------------------------------------------------
sub_3E2D:
    3E2D  push bp                                     
    3E2E  sub sp, 0x10                                
    3E31  mov bp, sp                                  
    3E33  mov word ptr [bp + 6], 1                    
L_3E38:
    3E38  mov ax, word ptr [bp + 6]                   
    3E3B  cmp ax, 8                                   
    3E3E  jl L_3E43                                   
    3E40  jmp L_3F6F                                  
L_3E43:
    3E43  mov bx, 0x28                                
    3E46  imul bx                                     
    3E48  mov bx, ax                                  
    3E4A  mov word ptr [bp], ax                       
    3E4D  cmp word ptr [bx + 0x3eae], 0               
    3E52  jne L_3E57                                  
    3E54  jmp L_3F69                                  
L_3E57:
    3E57  cmp word ptr [bx + 0x3eb0], 0               
    3E5C  jne L_3E61                                  
    3E5E  jmp L_3F61                                  
L_3E61:
    3E61  cmp word ptr [bx + 0x3eb0], 1               
    3E66  jne L_3E8C                                  
    3E68  call sub_7497                               
    3E6B  mov ax, word ptr [bp + 6]                   
    3E6E  mov bx, 0x28                                
    3E71  imul bx                                     
    3E73  mov bx, ax                                  
    3E75  push word ptr [bx + 0x3e9c]                 
    3E79  push word ptr [bx + 0x3e9a]                 
    3E7D  mov ax, 4                                   
    3E80  push ax                                     
    3E81  push word ptr [bp + 6]                      
    3E84  call sub_1E9D                               
    3E87  mov sp, bp                                  
    3E89  call sub_8A32                               
L_3E8C:
    3E8C  mov ax, word ptr [bp + 6]                   
    3E8F  mov bx, 0x28                                
    3E92  imul bx                                     
    3E94  mov bx, ax                                  
    3E96  cmp word ptr [bx + 0x3eb0], 3               
    3E9B  mov word ptr [bp], ax                       
    3E9E  jne L_3EB7                                  
    3EA0  push word ptr [bx + 0x3e9c]                 
    3EA4  push word ptr [bx + 0x3e9a]                 
    3EA8  mov ax, 5                                   
    3EAB  push ax                                     
    3EAC  push word ptr [bp + 6]                      
    3EAF  call sub_1E9D                               
    3EB2  mov sp, bp                                  
    3EB4  call sub_8A32                               
L_3EB7:
    3EB7  mov ax, word ptr [bp + 6]                   
    3EBA  mov bx, 0x28                                
    3EBD  imul bx                                     
    3EBF  mov bx, ax                                  
    3EC1  cmp word ptr [bx + 0x3eb0], 5               
    3EC6  mov word ptr [bp], ax                       
    3EC9  jne L_3EE2                                  
    3ECB  push word ptr [bx + 0x3e9c]                 
    3ECF  push word ptr [bx + 0x3e9a]                 
    3ED3  mov ax, 6                                   
    3ED6  push ax                                     
    3ED7  push word ptr [bp + 6]                      
    3EDA  call sub_1E9D                               
    3EDD  mov sp, bp                                  
    3EDF  call sub_8A32                               
L_3EE2:
    3EE2  mov ax, word ptr [bp + 6]                   
    3EE5  mov bx, 0x28                                
    3EE8  imul bx                                     
    3EEA  mov bx, ax                                  
    3EEC  inc word ptr [bx + 0x3eb0]                  
    3EF0  mov ax, word ptr [bx + 0x3eb0]              
    3EF4  cmp ax, word ptr [0x3fdc]                   
    3EF8  jne L_3F04                                  
    3EFA  push word ptr [bp + 6]                      
    3EFD  call sub_4703                               
    3F00  mov sp, bp                                  
    3F02  jmp L_3F69                                  
L_3F04:
    3F04  mov ax, word ptr [bp + 6]                   
    3F07  mov bx, 0x28                                
    3F0A  imul bx                                     
    3F0C  mov bx, ax                                  
    3F0E  cmp word ptr [bx + 0x3ea0], 9               
    3F13  mov word ptr [bp], ax                       
    3F16  jge L_3F69                                  
    3F18  mov ax, word ptr [0x3fdc]                   
    3F1B  sub ax, 0xa                                 
    3F1E  mov cx, word ptr [bx + 0x3eb0]              
    3F22  cmp cx, ax                                  
    3F24  jge L_3F69                                  
    3F26  mov ax, word ptr [bp + 6]                   
    3F29  mov bx, 0x28                                
    3F2C  imul bx                                     
    3F2E  mov bx, ax                                  
    3F30  mov cx, word ptr [bx + 0x3e9e]              
    3F34  mov ax, word ptr [bx + 0x3ea0]              
    3F38  mov word ptr [bp + 0xa], ax                 
    3F3B  inc ax                                      
    3F3C  push ax                                     
    3F3D  push cx                                     
    3F3E  mov word ptr [bp + 8], cx                   
    3F41  call sub_7207                               
    3F44  mov sp, bp                                  
    3F46  and ax, 0x2000                              
    3F49  jne L_3F69                                  
    3F4B  mov ax, word ptr [bp + 6]                   
    3F4E  mov bx, 0x28                                
    3F51  imul bx                                     
    3F53  mov bx, ax                                  
    3F55  mov ax, word ptr [0x3fdc]                   
    3F58  sub ax, 0xa                                 
    3F5B  mov word ptr [bx + 0x3eb0], ax              
    3F5F  jmp L_3F69                                  
L_3F61:
    3F61  push word ptr [bp + 6]                      
    3F64  call sub_3FED                               
    3F67  mov sp, bp                                  
L_3F69:
    3F69  inc word ptr [bp + 6]                       
    3F6C  jmp L_3E38                                  
L_3F6F:
    3F6F  mov ax, 1                                   
    3F72  mov word ptr [bp + 6], ax                   
    3F75  mov word ptr [bp + 0xe], ax                 
    3F78  mov word ptr [bp + 0xc], ax                 
L_3F7B:
    3F7B  mov ax, word ptr [bp + 6]                   
    3F7E  cmp ax, 8                                   
    3F81  jge L_3FD6                                  
    3F83  mov bx, 0x28                                
    3F86  imul bx                                     
    3F88  mov bx, ax                                  
    3F8A  cmp word ptr [bx + 0x3ea6], 6               
    3F8F  mov word ptr [bp], ax                       
    3F92  jne L_3FA0                                  
    3F94  cmp word ptr [bx + 0x3eae], 0               
    3F99  je L_3FA0                                   
    3F9B  mov word ptr [bp + 0xc], 0                  
L_3FA0:
    3FA0  mov ax, word ptr [bp + 6]                   
    3FA3  mov bx, 0x28                                
    3FA6  imul bx                                     
    3FA8  mov bx, ax                                  
    3FAA  mov word ptr [bp], ax                       
    3FAD  cmp word ptr [bx + 0x3ea8], 0               
    3FB2  je L_3FD1                                   
    3FB4  cmp word ptr [bx + 0x3ea6], 6               
    3FB9  je L_3FD1                                   
    3FBB  mov ax, word ptr [bp + 6]                   
    3FBE  mov bx, 0x28                                
    3FC1  imul bx                                     
    3FC3  mov bx, ax                                  
    3FC5  cmp word ptr [bx + 0x3eae], 0               
    3FCA  je L_3FD1                                   
    3FCC  mov word ptr [bp + 0xe], 0                  
L_3FD1:
    3FD1  inc word ptr [bp + 6]                       
    3FD4  jmp L_3F7B                                  
L_3FD6:
    3FD6  cmp word ptr [bp + 0xc], 0                  
    3FDA  je L_3FDF                                   
    3FDC  call sub_7441                               
L_3FDF:
    3FDF  cmp word ptr [bp + 0xe], 0                  
    3FE3  je L_3FE8                                   
    3FE5  call sub_7564                               
L_3FE8:
    3FE8  add sp, 0x10                                
    3FEB  pop bp                                      
    3FEC  ret                                         

;----------------------------------------------------------------------------
sub_3FED:
    3FED  push bp                                     
    3FEE  sub sp, 0x12                                
    3FF1  mov bp, sp                                  
    3FF3  mov ax, word ptr [bp + 0x16]                
    3FF6  mov bx, 0x28                                
    3FF9  imul bx                                     
    3FFB  mov bx, ax                                  
    3FFD  mov cx, word ptr [bx + 0x3e9a]              
    4001  mov dx, word ptr [bx + 0x3e9e]              
    4005  mov word ptr [bp + 4], cx                   
    4008  mov cx, word ptr [bx + 0x3ea2]              
    400C  mov word ptr [bp + 8], cx                   
    400F  mov cx, word ptr [bx + 0x3e9c]              
    4013  mov word ptr [bp + 0xa], cx                 
    4016  mov cx, word ptr [bx + 0x3ea0]              
    401A  mov word ptr [bp + 0xc], cx                 
    401D  mov cx, word ptr [bx + 0x3ea4]              
    4021  mov word ptr [bp + 0xe], cx                 
    4024  mov word ptr [bp + 6], dx                   
    4027  mov ax, word ptr [bx + 0x3ea6]              
    402B  jmp L_423F                                  
L_402E:
    402E  cmp word ptr [bp + 0xa], 0xb4               
    4033  jl L_4038                                   
    4035  jmp L_4150                                  
L_4038:
    4038  cmp word ptr [bp + 8], 0                    
    403C  je L_4041                                   
    403E  jmp L_4150                                  
L_4041:
    4041  mov ax, word ptr [bp + 0x16]                
    4044  mov bx, 0x28                                
    4047  imul bx                                     
    4049  mov bx, ax                                  
    404B  mov word ptr [bp], ax                       
    404E  cmp word ptr [bx + 0x3ea8], 0               
    4053  jne L_4058                                  
    4055  jmp L_4111                                  
L_4058:
    4058  cmp word ptr [bx + 0x3eaa], 0               
    405D  jne L_406B                                  
    405F  mov word ptr [bx + 0x3ea6], 6               
    4065  call sub_7430                               
    4068  jmp L_4253                                  
L_406B:
    406B  mov ax, word ptr [bp + 0x16]                
    406E  mov bx, 0x28                                
    4071  imul bx                                     
    4073  mov bx, ax                                  
    4075  dec word ptr [bx + 0x3eaa]                  
    4079  mov ax, word ptr [bx + 0x3eaa]              
    407D  mov cx, 8                                   
    4080  cdq                                         
    4081  idiv cx                                     
    4083  mov word ptr [bp + 0x10], dx                
    4086  jmp L_4100                                  
L_4088:
    4088  push word ptr [bp + 0xa]                    
    408B  push word ptr [bp + 4]                      
    408E  mov ax, 1                                   
    4091  push ax                                     
    4092  push word ptr [bp + 0x16]                   
    4095  call sub_1E9D                               
    4098  mov sp, bp                                  
    409A  call sub_8A32                               
    409D  call sub_7559                               
    40A0  jmp L_4253                                  
L_40A3:
    40A3  push word ptr [bp + 0xa]                    
    40A6  push word ptr [bp + 4]                      
    40A9  xor ax, ax                                  
    40AB  push ax                                     
    40AC  push word ptr [bp + 0x16]                   
    40AF  call sub_1E9D                               
    40B2  mov sp, bp                                  
    40B4  call sub_8A32                               
    40B7  call sub_7559                               
    40BA  jmp L_4253                                  
L_40BD:
    40BD  push word ptr [bp + 0xa]                    
    40C0  push word ptr [bp + 4]                      
    40C3  mov ax, 2                                   
    40C6  push ax                                     
    40C7  push word ptr [bp + 0x16]                   
    40CA  call sub_1E9D                               
    40CD  mov sp, bp                                  
    40CF  call sub_8A32                               
    40D2  call sub_7559                               
    40D5  jmp L_4253                                  
L_40D8:
    40D8  push word ptr [bp + 0xa]                    
    40DB  push word ptr [bp + 4]                      
    40DE  xor ax, ax                                  
    40E0  push ax                                     
    40E1  push word ptr [bp + 0x16]                   
    40E4  call sub_1E9D                               
    40E7  mov sp, bp                                  
    40E9  call sub_8A32                               
    40EC  call sub_7559                               
    40EF  jmp L_4253                                  
          ; jump table (switch at 4109, values 0..6, default L_410E)
          ;   case 0 -> L_4088
          ;   case 1 -> L_410E
          ;   case 2 -> L_40A3
          ;   case 3 -> L_410E
          ;   case 4 -> L_40BD
          ;   case 5 -> L_410E
          ;   case 6 -> L_40D8
L_4100:
    4100  mov si, dx                                  
    4102  cmp si, 7                                   
    4105  jae L_410E                                  
    4107  shl si, 1                                   
    4109  jmp word ptr cs:[si + 0x40f2]               
L_410E:
    410E  jmp L_4253                                  
L_4111:
    4111  mov ax, word ptr [bp + 0xc]                 
    4114  inc ax                                      
    4115  push ax                                     
    4116  push word ptr [bp + 6]                      
    4119  call sub_7207                               
    411C  mov sp, bp                                  
    411E  and ax, 0xfdf                               
    4121  cmp ax, 0xfdf                               
    4124  jne L_4129                                  
    4126  jmp L_4253                                  
L_4129:
    4129  mov ax, word ptr [bp + 0xc]                 
    412C  inc ax                                      
    412D  push ax                                     
    412E  push word ptr [bp + 6]                      
    4131  call sub_5602                               
    4134  mov sp, bp                                  
    4136  test ax, ax                                 
    4138  je L_413D                                   
    413A  jmp L_4253                                  
L_413D:
    413D  mov ax, word ptr [bp + 0x16]                
    4140  mov bx, 0x28                                
    4143  imul bx                                     
    4145  mov bx, ax                                  
    4147  mov word ptr [bx + 0x3ea8], 1               
    414D  jmp L_4253                                  
L_4150:
    4150  mov ax, word ptr [bp + 0x16]                
    4153  mov bx, 0x28                                
    4156  imul bx                                     
    4158  mov bx, ax                                  
    415A  mov word ptr [bx + 0x3eaa], 0xf             
    4160  mov word ptr [bx + 0x3ea8], 0               
    4166  jmp L_4253                                  
L_4169:
    4169  cmp word ptr [bp + 8], 0                    
    416D  jne L_41B4                                  
    416F  cmp word ptr [bp + 0xa], 0xb4               
    4174  jge L_41B4                                  
    4176  mov ax, word ptr [bp + 0xc]                 
    4179  inc ax                                      
    417A  push ax                                     
    417B  push word ptr [bp + 6]                      
    417E  call sub_7207                               
    4181  mov sp, bp                                  
    4183  and ax, 0xfdf                               
    4186  cmp ax, 0xfdf                               
    4189  je L_41AC                                   
    418B  mov ax, word ptr [bp + 0x16]                
    418E  mov bx, 0x28                                
    4191  imul bx                                     
    4193  mov bx, ax                                  
    4195  mov word ptr [bx + 0x3ea6], 6               
    419B  mov word ptr [bx + 0x3eaa], 0               
    41A1  mov ax, 6                                   
    41A4  push ax                                     
    41A5  call sub_7430                               
    41A8  mov sp, bp                                  
    41AA  jmp L_41B4                                  
L_41AC:
    41AC  push word ptr [bp + 0x16]                   
    41AF  call sub_4296                               
    41B2  mov sp, bp                                  
L_41B4:
    41B4  cmp word ptr [bp + 8], 0                    
    41B8  je L_41BD                                   
    41BA  jmp L_4253                                  
L_41BD:
    41BD  cmp word ptr [bp + 0xa], 0xb4               
    41C2  jge L_41C7                                  
    41C4  jmp L_4253                                  
L_41C7:
    41C7  push word ptr [bp + 0x16]                   
    41CA  call sub_4296                               
    41CD  mov sp, bp                                  
    41CF  jmp L_4253                                  
L_41D2:
    41D2  cmp word ptr [bp + 0xe], 0                  
    41D6  jne L_41E6                                  
    41D8  mov ax, word ptr [bp + 0x16]                
    41DB  mov bx, 0x28                                
    41DE  imul bx                                     
    41E0  mov bx, ax                                  
    41E2  inc word ptr [bx + 0x3eb2]                  
L_41E6:
    41E6  cmp word ptr [bp + 0xa], 0xb4               
    41EB  jl L_41F7                                   
    41ED  push word ptr [bp + 0x16]                   
    41F0  call sub_4296                               
    41F3  mov sp, bp                                  
    41F5  jmp L_421A                                  
L_41F7:
    41F7  mov ax, word ptr [bp + 0xc]                 
    41FA  inc ax                                      
    41FB  push ax                                     
    41FC  push word ptr [bp + 6]                      
    41FF  call sub_7207                               
    4202  mov sp, bp                                  
    4204  and ax, 0xfdf                               
    4207  cmp ax, 0xfdf                               
    420A  jne L_421A                                  
    420C  cmp word ptr [bp + 0xe], 0                  
    4210  jne L_421A                                  
    4212  push word ptr [bp + 0x16]                   
    4215  call sub_4296                               
    4218  mov sp, bp                                  
L_421A:
    421A  mov ax, word ptr [bp + 0x16]                
    421D  mov bx, 0x28                                
    4220  imul bx                                     
    4222  mov bx, ax                                  
    4224  push word ptr [bx + 0x3e9e]                 
    4228  call sub_3962                               
    422B  mov sp, bp                                  
    422D  jmp L_4253                                  
          ; value table (switch at 4249)
          ;   case 6 -> L_41D2
          ;   case 0 -> L_4169
          ;   case 4 -> L_4169
          ;   case -1 -> L_402E
L_423F:
    423F  mov si, 0xc                                 
L_4242:
    4242  cmp ax, word ptr cs:[si + 0x422f]           
    4247  jne L_424E                                  
    4249  jmp word ptr cs:[si + 0x4231]               
L_424E:
    424E  sub si, 4                                   
    4251  jns L_4242                                  
L_4253:
    4253  mov ax, word ptr [bp + 0x16]                
    4256  mov bx, 0x28                                
    4259  imul bx                                     
    425B  mov bx, ax                                  
    425D  cmp word ptr [bx + 0x3ea6], -1              
    4262  mov word ptr [bp], ax                       
    4265  je L_4291                                   
    4267  cmp word ptr [bx + 0x3ea6], 6               
    426C  je L_427B                                   
    426E  cmp word ptr [0x3fda], 0                    
    4273  je L_427B                                   
    4275  dec word ptr [0x3fda]                       
    4279  jmp L_4291                                  
L_427B:
    427B  mov ax, word ptr [bp + 0x16]                
    427E  mov bx, 0x28                                
    4281  imul bx                                     
    4283  mov bx, ax                                  
    4285  push word ptr [bx + 0x3ea6]                 
    4289  push word ptr [bp + 0x16]                   
    428C  call sub_433B                               
    428F  mov sp, bp                                  
L_4291:
    4291  add sp, 0x12                                
    4294  pop bp                                      
    4295  ret                                         

;----------------------------------------------------------------------------
sub_4296:
    4296  push bp                                     
    4297  sub sp, 0xe                                 
    429A  mov bp, sp                                  
    429C  mov ax, word ptr [bp + 0x12]                
    429F  mov bx, 0x28                                
    42A2  imul bx                                     
    42A4  mov bx, ax                                  
    42A6  cmp word ptr [bx + 0x3ea6], 6               
    42AB  mov word ptr [bp], ax                       
    42AE  jne L_42C9                                  
    42B0  cmp word ptr [bx + 0x3eb2], 1               
    42B5  jle L_42C9                                  
    42B7  mov ax, word ptr [bp + 0x12]                
    42BA  mov bx, 0x28                                
    42BD  imul bx                                     
    42BF  mov bx, ax                                  
    42C1  mov word ptr [bx + 0x3eb0], 1               
    42C7  jmp L_42D9                                  
L_42C9:
    42C9  mov ax, word ptr [bp + 0x12]                
    42CC  mov bx, 0x28                                
    42CF  imul bx                                     
    42D1  mov bx, ax                                  
    42D3  mov word ptr [bx + 0x3eb2], 0               
L_42D9:
    42D9  mov ax, word ptr [bp + 0x12]                
    42DC  mov bx, 0x28                                
    42DF  imul bx                                     
    42E1  mov bx, ax                                  
    42E3  mov word ptr [bx + 0x3ea6], 0xffff          
    42E9  mov word ptr [bx + 0x3eaa], 0xf             
    42EF  mov word ptr [bx + 0x3ea8], 0               
    42F5  push word ptr [bx + 0x3e9c]                 
    42F9  push word ptr [bx + 0x3e9a]                 
    42FD  xor ax, ax                                  
    42FF  push ax                                     
    4300  push word ptr [bp + 0x12]                   
    4303  call sub_1E9D                               
    4306  mov sp, bp                                  
    4308  mov word ptr [bp + 0xc], ax                 
    430B  call sub_8A32                               
    430E  mov word ptr [bp + 0xa], 2                  
    4313  mov word ptr [bp + 8], 1                    
L_4318:
    4318  cmp word ptr [bp + 8], 8                    
    431C  jge L_4336                                  
    431E  mov ax, word ptr [bp + 0xa]                 
    4321  and ax, word ptr [bp + 0xc]                 
    4324  je L_432E                                   
    4326  push word ptr [bp + 8]                      
    4329  call sub_4703                               
    432C  mov sp, bp                                  
L_432E:
    432E  shl word ptr [bp + 0xa], 1                  
    4331  inc word ptr [bp + 8]                       
    4334  jmp L_4318                                  
L_4336:
    4336  add sp, 0xe                                 
    4339  pop bp                                      
    433A  ret                                         

;----------------------------------------------------------------------------
sub_433B:
    433B  push bp                                     
    433C  sub sp, 0x22                                
    433F  mov bp, sp                                  
    4341  mov word ptr [bp + 0x20], 1                 
    4346  mov ax, word ptr [bp + 0x26]                
    4349  mov bx, 0x28                                
    434C  imul bx                                     
    434E  mov bx, ax                                  
    4350  mov cx, word ptr [bx + 0x3e9a]              
    4354  mov dx, word ptr [bx + 0x3e9e]              
    4358  mov word ptr [bp + 0x12], dx                
    435B  mov dx, word ptr [bx + 0x3ea2]              
    435F  mov word ptr [bp + 0x16], dx                
    4362  mov dx, word ptr [bx + 0x3e9c]              
    4366  mov word ptr [bp + 0x10], dx                
    4369  mov dx, word ptr [bx + 0x3ea0]              
    436D  mov word ptr [bp + 0x14], dx                
    4370  mov dx, word ptr [bx + 0x3ea4]              
    4374  mov word ptr [bp + 0x1a], cx                
    4377  mov word ptr [bp + 0xe], cx                 
    437A  mov cx, word ptr [bp + 0x10]                
    437D  mov word ptr [bp + 0x1c], cx                
    4380  mov word ptr [bp + 0x18], dx                
    4383  cmp word ptr [bx + 0x3eb0], 0               
    4388  je L_439A                                   
    438A  push word ptr [bp + 0x26]                   
    438D  call sub_4853                               
    4390  mov sp, bp                                  
    4392  mov ax, 1                                   
    4395  add sp, 0x22                                
    4398  pop bp                                      
    4399  ret                                         
L_439A:
    439A  mov ax, word ptr [bp + 0x26]                
    439D  mov bx, 0x28                                
    43A0  imul bx                                     
    43A2  mov bx, ax                                  
    43A4  cmp word ptr [bx + 0x3ea6], 6               
    43A9  jne L_4406                                  
    43AB  mov ax, word ptr [bp + 0x28]                
    43AE  cmp ax, 4                                   
    43B1  je L_43B7                                   
    43B3  test ax, ax                                 
    43B5  jne L_4406                                  
L_43B7:
    43B7  push word ptr [bp + 0x10]                   
    43BA  push word ptr [bp + 0xe]                    
    43BD  mov ax, 3                                   
    43C0  push ax                                     
    43C1  push word ptr [bp + 0x26]                   
    43C4  call sub_1E9D                               
    43C7  mov sp, bp                                  
    43C9  mov word ptr [bp + 0x1e], ax                
    43CC  call sub_8A32                               
    43CF  mov ax, word ptr [bp + 0x1e]                
    43D2  and ax, 1                                   
    43D5  je L_43EB                                   
    43D7  call sub_5658                               
    43DA  cmp ax, word ptr [bp + 0x10]                
    43DD  jl L_43EB                                   
    43DF  push word ptr [bp + 0x26]                   
    43E2  mov ax, 1                                   
    43E5  push ax                                     
    43E6  call sub_5668                               
    43E9  mov sp, bp                                  
L_43EB:
    43EB  mov ax, word ptr [bp + 0x1e]                
    43EE  and ax, 0x3f00                              
    43F1  je L_43FE                                   
    43F3  push word ptr [bp + 0x1e]                   
    43F6  push word ptr [bp + 0x26]                   
    43F9  call sub_39E7                               
    43FC  mov sp, bp                                  
L_43FE:
    43FE  mov ax, 1                                   
    4401  add sp, 0x22                                
    4404  pop bp                                      
    4405  ret                                         
L_4406:
    4406  cmp word ptr [bp + 0xe], 0x124              
    440B  jne L_4413                                  
    440D  cmp word ptr [bp + 0x28], 0                 
    4411  je L_4438                                   
L_4413:
    4413  cmp word ptr [bp + 0xe], 0xc                
    4417  jne L_441F                                  
    4419  cmp word ptr [bp + 0x28], 4                 
    441D  je L_4438                                   
L_441F:
    441F  cmp word ptr [bp + 0x10], 0xb4              
    4424  jne L_442C                                  
    4426  cmp word ptr [bp + 0x28], 6                 
    442A  je L_4438                                   
L_442C:
    442C  cmp word ptr [bp + 0x10], 0x12              
    4430  jne L_443D                                  
    4432  cmp word ptr [bp + 0x28], 2                 
    4436  jne L_443D                                  
L_4438:
    4438  mov word ptr [bp + 0x20], 0                 
L_443D:
    443D  cmp word ptr [bp + 0x20], 0                 
    4441  jne L_4446                                  
    4443  jmp L_4664                                  
L_4446:
    4446  mov ax, word ptr [bp + 0x28]                
    4449  jmp L_44B7                                  
L_444B:
    444B  add word ptr [bp + 0xe], 4                  
    444F  jmp L_44C6                                  
L_4451:
    4451  sub word ptr [bp + 0xe], 4                  
    4455  jmp L_44C6                                  
L_4457:
    4457  mov ax, word ptr [bp + 0x26]                
    445A  mov bx, 0x28                                
    445D  imul bx                                     
    445F  mov bx, ax                                  
    4461  mov word ptr [bp], ax                       
    4464  cmp word ptr [bx + 0x3eac], 0               
    4469  je L_448D                                   
    446B  mov word ptr [bx + 0x3eac], 0               
    4471  push word ptr [bp + 0x10]                   
    4474  push word ptr [bp + 0xe]                    
    4477  call sub_2334                               
    447A  mov sp, bp                                  
    447C  mov ax, word ptr [bp + 0x10]                
    447F  add ax, 0x15                                
    4482  push ax                                     
    4483  push word ptr [bp + 0xe]                    
    4486  call sub_225C                               
    4489  mov sp, bp                                  
    448B  jmp L_4498                                  
L_448D:
    448D  push word ptr [bp + 0x10]                   
    4490  push word ptr [bp + 0xe]                    
    4493  call sub_22E8                               
    4496  mov sp, bp                                  
L_4498:
    4498  push word ptr [bp + 0x28]                   
    449B  push word ptr [bp + 0x10]                   
    449E  push word ptr [bp + 0xe]                    
    44A1  call sub_6DFE                               
    44A4  mov sp, bp                                  
    44A6  push word ptr [bp + 0x14]                   
    44A9  push word ptr [bp + 0x12]                   
    44AC  call sub_5AE0                               
    44AF  mov sp, bp                                  
    44B1  add word ptr [bp + 0x10], 6                 
    44B5  jmp L_44C6                                  
L_44B7:
    44B7  cmp ax, 6                                   
    44BA  je L_4457                                   
    44BC  cmp ax, 4                                   
    44BF  je L_4451                                   
    44C1  cmp ax, 0                                   
    44C4  je L_444B                                   
L_44C6:
    44C6  mov ax, word ptr [bp + 0x28]                
    44C9  jmp L_45B4                                  
L_44CC:
    44CC  push word ptr [bp + 0x10]                   
    44CF  push word ptr [bp + 0xe]                    
    44D2  mov ax, 3                                   
    44D5  push ax                                     
    44D6  push word ptr [bp + 0x26]                   
    44D9  call sub_1E9D                               
    44DC  mov sp, bp                                  
    44DE  mov word ptr [bp + 0x1e], ax                
    44E1  call sub_8A32                               
    44E4  mov ax, word ptr [bp + 0x1e]                
    44E7  and ax, 1                                   
    44EA  je L_4500                                   
    44EC  call sub_5658                               
    44EF  cmp ax, word ptr [bp + 0x10]                
    44F2  jl L_4500                                   
    44F4  push word ptr [bp + 0x26]                   
    44F7  mov ax, 1                                   
    44FA  push ax                                     
    44FB  call sub_5668                               
    44FE  mov sp, bp                                  
L_4500:
    4500  mov ax, word ptr [bp + 0x1e]                
    4503  and ax, 0x3f00                              
    4506  jne L_450B                                  
    4508  jmp L_45CC                                  
L_450B:
    450B  push word ptr [bp + 0x1e]                   
    450E  push word ptr [bp + 0x26]                   
    4511  call sub_39E7                               
    4514  mov sp, bp                                  
    4516  jmp L_45CC                                  
L_4519:
    4519  mov ax, word ptr [bp + 0x26]                
    451C  mov bx, 0x28                                
    451F  imul bx                                     
    4521  mov bx, ax                                  
    4523  mov word ptr [bx + 0x3eaa], 0xf             
    4529  mov word ptr [bx + 0x3ea8], 0               
    452F  push word ptr [bp + 0x10]                   
    4532  push word ptr [bp + 0xe]                    
    4535  xor ax, ax                                  
    4537  push ax                                     
    4538  push word ptr [bp + 0x26]                   
    453B  call sub_1E9D                               
    453E  mov sp, bp                                  
    4540  mov word ptr [bp + 0x1e], ax                
    4543  call sub_8A32                               
    4546  mov word ptr [0x3fda], 1                    
    454C  mov ax, word ptr [bp + 0x1e]                
    454F  and ax, 0xfe                                
    4552  je L_4584                                   
    4554  push word ptr [bp + 0x1e]                   
    4557  push word ptr [bp + 0x28]                   
    455A  call sub_466C                               
    455D  mov sp, bp                                  
    455F  test ax, ax                                 
    4561  jne L_4584                                  
    4563  mov ax, word ptr [bp + 0x1a]                
    4566  mov bx, word ptr [bp + 0x1c]                
    4569  push bx                                     
    456A  push ax                                     
    456B  xor cx, cx                                  
    456D  push cx                                     
    456E  push word ptr [bp + 0x26]                   
    4571  mov word ptr [bp + 0xe], ax                 
    4574  mov word ptr [bp + 0x10], bx                
    4577  call sub_1E9D                               
    457A  mov sp, bp                                  
    457C  call sub_8A32                               
    457F  mov word ptr [bp + 0x20], 0                 
L_4584:
    4584  mov ax, word ptr [bp + 0x1e]                
    4587  test ax, 1                                  
    458A  jne L_4591                                  
    458C  and ax, 0x3f00                              
    458F  je L_45CC                                   
L_4591:
    4591  mov ax, word ptr [bp + 0x1a]                
    4594  mov bx, word ptr [bp + 0x1c]                
    4597  push bx                                     
    4598  push ax                                     
    4599  xor cx, cx                                  
    459B  push cx                                     
    459C  push word ptr [bp + 0x26]                   
    459F  mov word ptr [bp + 0xe], ax                 
    45A2  mov word ptr [bp + 0x10], bx                
    45A5  call sub_1E9D                               
    45A8  mov sp, bp                                  
    45AA  call sub_8A32                               
    45AD  mov word ptr [bp + 0x20], 0                 
    45B2  jmp L_45CC                                  
L_45B4:
    45B4  cmp ax, 0                                   
    45B7  jne L_45BC                                  
    45B9  jmp L_4519                                  
L_45BC:
    45BC  cmp ax, 4                                   
    45BF  jne L_45C4                                  
    45C1  jmp L_4519                                  
L_45C4:
    45C4  cmp ax, 6                                   
    45C7  jne L_45CC                                  
    45C9  jmp L_44CC                                  
L_45CC:
    45CC  cmp word ptr [bp + 0x20], 0                 
    45D0  je L_45E5                                   
    45D2  mov ax, word ptr [bp + 0x26]                
    45D5  mov bx, 0x28                                
    45D8  imul bx                                     
    45DA  mov bx, ax                                  
    45DC  mov ax, word ptr [bp + 0x28]                
    45DF  mov word ptr [bx + 0x3ea6], ax              
    45E3  jmp L_4601                                  
L_45E5:
    45E5  mov ax, word ptr [bp + 0x26]                
    45E8  mov bx, 0x28                                
    45EB  imul bx                                     
    45ED  mov bx, ax                                  
    45EF  push word ptr [bp + 0x28]                   
    45F2  mov word ptr [bp], bx                       
    45F5  call sub_55BD                               
    45F8  mov sp, bp                                  
    45FA  mov si, word ptr [bp]                       
    45FD  mov word ptr [si + 0x3ea6], ax              
L_4601:
    4601  mov ax, word ptr [bp + 0x26]                
    4604  mov bx, 0x28                                
    4607  imul bx                                     
    4609  mov bx, ax                                  
    460B  mov cx, word ptr [bp + 0xe]                 
    460E  mov word ptr [bx + 0x3e9a], cx              
    4612  mov dx, word ptr [bp + 0x10]                
    4615  mov word ptr [bx + 0x3e9c], dx              
    4619  sub cx, 0xc                                 
    461C  mov word ptr [bp], ax                       
    461F  mov ax, cx                                  
    4621  mov word ptr [bp + 4], ax                   
    4624  mov word ptr [bp + 2], bx                   
    4627  mov bx, 0x14                                
    462A  cdq                                         
    462B  idiv bx                                     
    462D  mov bx, word ptr [bp + 2]                   
    4630  mov word ptr [bx + 0x3e9e], ax              
    4634  mov bx, word ptr [bp]                       
    4637  mov ax, word ptr [bp + 0x10]                
    463A  sub ax, 0x12                                
    463D  mov word ptr [bp + 8], ax                   
    4640  mov cx, 0x12                                
    4643  cdq                                         
    4644  idiv cx                                     
    4646  mov word ptr [bx + 0x3ea0], ax              
    464A  mov ax, word ptr [bp + 4]                   
    464D  mov cx, 0x14                                
    4650  cdq                                         
    4651  idiv cx                                     
    4653  mov word ptr [bx + 0x3ea2], dx              
    4657  mov ax, word ptr [bp + 8]                   
    465A  mov cx, 0x12                                
    465D  cdq                                         
    465E  idiv cx                                     
    4660  mov word ptr [bx + 0x3ea4], dx              
L_4664:
    4664  mov ax, word ptr [bp + 0x20]                
    4667  add sp, 0x22                                
    466A  pop bp                                      
    466B  ret                                         

;----------------------------------------------------------------------------
sub_466C:
    466C  push bp                                     
    466D  sub sp, 8                                   
    4670  mov bp, sp                                  
    4672  mov ax, 1                                   
    4675  mov word ptr [bp + 6], 2                    
    467A  mov word ptr [bp + 4], ax                   
    467D  mov word ptr [bp + 2], ax                   
L_4680:
    4680  cmp word ptr [bp + 4], 8                    
    4684  jge L_46AA                                  
    4686  mov ax, word ptr [bp + 0xe]                 
    4689  and ax, word ptr [bp + 6]                   
    468C  je L_46A2                                   
    468E  push word ptr [bp + 0xc]                    
    4691  push word ptr [bp + 4]                      
    4694  call sub_433B                               
    4697  mov sp, bp                                  
    4699  test ax, ax                                 
    469B  jne L_46A2                                  
    469D  mov word ptr [bp + 2], 0                    
L_46A2:
    46A2  shl word ptr [bp + 6], 1                    
    46A5  inc word ptr [bp + 4]                       
    46A8  jmp L_4680                                  
L_46AA:
    46AA  mov ax, word ptr [bp + 2]                   
    46AD  add sp, 8                                   
    46B0  pop bp                                      
    46B1  ret                                         

;----------------------------------------------------------------------------
sub_46B2:
    46B2  push bp                                     
    46B3  sub sp, 8                                   
    46B6  mov bp, sp                                  
    46B8  mov ax, 1                                   
    46BB  mov word ptr [bp + 6], 2                    
    46C0  mov word ptr [bp + 4], ax                   
    46C3  mov word ptr [bp + 2], ax                   
L_46C6:
    46C6  mov ax, word ptr [bp + 4]                   
    46C9  cmp ax, 8                                   
    46CC  jge L_46FB                                  
    46CE  mov bx, word ptr [bp + 0xc]                 
    46D1  and bx, word ptr [bp + 6]                   
    46D4  je L_46F3                                   
    46D6  mov bx, 0x28                                
    46D9  imul bx                                     
    46DB  mov bx, ax                                  
    46DD  cmp word ptr [bx + 0x3eb0], 0               
    46E2  je L_46EE                                   
    46E4  push word ptr [bp + 4]                      
    46E7  call sub_4853                               
    46EA  mov sp, bp                                  
    46EC  jmp L_46F3                                  
L_46EE:
    46EE  mov word ptr [bp + 2], 0                    
L_46F3:
    46F3  shl word ptr [bp + 6], 1                    
    46F6  inc word ptr [bp + 4]                       
    46F9  jmp L_46C6                                  
L_46FB:
    46FB  mov ax, word ptr [bp + 2]                   
    46FE  add sp, 8                                   
    4701  pop bp                                      
    4702  ret                                         

;----------------------------------------------------------------------------
sub_4703:
    4703  push bp                                     
    4704  sub sp, 4                                   
    4707  mov bp, sp                                  
    4709  mov ax, word ptr [bp + 8]                   
    470C  mov bx, 0x28                                
    470F  imul bx                                     
    4711  mov bx, ax                                  
    4713  mov word ptr [bp], ax                       
    4716  cmp word ptr [bx + 0x3eae], 0               
    471B  je L_472B                                   
    471D  mov word ptr [bx + 0x3eae], 0               
    4723  push word ptr [bp + 8]                      
    4726  call sub_07D3                               
    4729  mov sp, bp                                  
L_472B:
    472B  add sp, 4                                   
    472E  pop bp                                      
    472F  ret                                         

;----------------------------------------------------------------------------
sub_4730:
    4730  push bp                                     
    4731  sub sp, 2                                   
    4734  mov bp, sp                                  
    4736  mov ax, word ptr [bp + 6]                   
    4739  mov bx, 0x28                                
    473C  imul bx                                     
    473E  mov bx, ax                                  
    4740  mov ax, word ptr [bx + 0x3e9c]              
    4744  add sp, 2                                   
    4747  pop bp                                      
    4748  ret                                         

;----------------------------------------------------------------------------
sub_4749:
    4749  push bp                                     
    474A  sub sp, 4                                   
    474D  mov bp, sp                                  
    474F  mov ax, word ptr [bp + 8]                   
    4752  mov bx, 0x28                                
    4755  imul bx                                     
    4757  mov bx, ax                                  
    4759  mov word ptr [bp], ax                       
    475C  cmp word ptr [bx + 0x3eae], 0               
    4761  je L_476C                                   
    4763  mov ax, word ptr [bx + 0x3ea6]              
    4767  add sp, 4                                   
    476A  pop bp                                      
    476B  ret                                         
L_476C:
    476C  mov ax, 0xffff                              
    476F  add sp, 4                                   
    4772  pop bp                                      
    4773  ret                                         

;----------------------------------------------------------------------------
sub_4774:
    4774  push bp                                     
    4775  sub sp, 8                                   
    4778  mov bp, sp                                  
    477A  mov word ptr [bp + 4], 2                    
    477F  mov word ptr [bp + 6], 0                    
    4784  mov word ptr [bp + 2], 1                    
L_4789:
    4789  mov ax, word ptr [bp + 2]                   
    478C  cmp ax, 8                                   
    478F  jge L_47AD                                  
    4791  mov bx, 0x28                                
    4794  imul bx                                     
    4796  mov bx, ax                                  
    4798  cmp word ptr [bx + 0x3eae], 0               
    479D  je L_47A5                                   
    479F  mov ax, word ptr [bp + 4]                   
    47A2  or word ptr [bp + 6], ax                    
L_47A5:
    47A5  shl word ptr [bp + 4], 1                    
    47A8  inc word ptr [bp + 2]                       
    47AB  jmp L_4789                                  
L_47AD:
    47AD  mov ax, word ptr [bp + 6]                   
    47B0  add sp, 8                                   
    47B3  pop bp                                      
    47B4  ret                                         

;----------------------------------------------------------------------------
sub_47B5:
    47B5  push bp                                     
    47B6  sub sp, 6                                   
    47B9  mov bp, sp                                  
    47BB  mov word ptr [bp + 4], 2                    
    47C0  mov word ptr [bp + 2], 1                    
L_47C5:
    47C5  mov ax, word ptr [bp + 2]                   
    47C8  cmp ax, 8                                   
    47CB  jge L_47F3                                  
    47CD  mov bx, 0x28                                
    47D0  imul bx                                     
    47D2  mov bx, ax                                  
    47D4  cmp word ptr [bx + 0x3eae], 0               
    47D9  je L_47EB                                   
    47DB  mov ax, word ptr [bp + 0xa]                 
    47DE  and ax, word ptr [bp + 4]                   
    47E1  je L_47EB                                   
    47E3  push word ptr [bp + 2]                      
    47E6  call sub_4703                               
    47E9  mov sp, bp                                  
L_47EB:
    47EB  shl word ptr [bp + 4], 1                    
    47EE  inc word ptr [bp + 2]                       
    47F1  jmp L_47C5                                  
L_47F3:
    47F3  add sp, 6                                   
    47F6  pop bp                                      
    47F7  ret                                         

;----------------------------------------------------------------------------
sub_47F8:
    47F8  push bp                                     
    47F9  sub sp, 0xa                                 
    47FC  mov bp, sp                                  
    47FE  mov word ptr [bp + 8], 0                    
    4803  mov word ptr [bp + 4], 1                    
L_4808:
    4808  mov ax, word ptr [bp + 4]                   
    480B  cmp ax, 8                                   
    480E  jge L_484B                                  
    4810  mov bx, 0x28                                
    4813  imul bx                                     
    4815  mov bx, ax                                  
    4817  mov word ptr [bp], ax                       
    481A  cmp word ptr [bx + 0x3eae], 0               
    481F  je L_4846                                   
    4821  cmp word ptr [bx + 0x3eb0], 0xa             
    4826  jge L_4846                                  
    4828  mov ax, word ptr [bp + 4]                   
    482B  mov bx, 0x28                                
    482E  imul bx                                     
    4830  mov bx, ax                                  
    4832  mov word ptr [bp], ax                       
    4835  cmp word ptr [bx + 0x3eb0], 0               
    483A  jne L_4843                                  
    483C  cmp word ptr [bx + 0x3ea8], 0               
    4841  je L_4846                                   
L_4843:
    4843  inc word ptr [bp + 8]                       
L_4846:
    4846  inc word ptr [bp + 4]                       
    4849  jmp L_4808                                  
L_484B:
    484B  mov ax, word ptr [bp + 8]                   
    484E  add sp, 0xa                                 
    4851  pop bp                                      
    4852  ret                                         

;----------------------------------------------------------------------------
sub_4853:
    4853  push bp                                     
    4854  sub sp, 0xa                                 
    4857  mov bp, sp                                  
    4859  mov ax, word ptr [bp + 0xe]                 
    485C  mov bx, 0x28                                
    485F  imul bx                                     
    4861  mov bx, ax                                  
    4863  push word ptr [bx + 0x3e9c]                 
    4867  push word ptr [bx + 0x3e9a]                 
    486B  mov ax, 6                                   
    486E  push ax                                     
    486F  push word ptr [bp + 0xe]                    
    4872  call sub_1E9D                               
    4875  mov sp, bp                                  
    4877  mov word ptr [bp + 8], ax                   
    487A  call sub_8A32                               
    487D  mov ax, word ptr [bp + 8]                   
    4880  and ax, 1                                   
    4883  je L_4890                                   
    4885  call sub_68C9                               
    4888  call sub_7807                               
    488B  call sub_569B                               
    488E  jmp L_4893                                  
L_4890:
    4890  call sub_3B26                               
L_4893:
    4893  push word ptr [bp + 0xe]                    
    4896  call sub_4703                               
    4899  mov sp, bp                                  
    489B  add sp, 0xa                                 
    489E  pop bp                                      
    489F  ret                                         

;----------------------------------------------------------------------------
sub_48A0:
    48A0  push bp                                     
    48A1  sub sp, 2                                   
    48A4  mov bp, sp                                  
    48A6  mov ax, 4                                   
    48A9  xor bx, bx                                  
    48AB  mov cx, 7                                   
    48AE  mov dx, 9                                   
    48B1  mov word ptr [0x3fe4], dx                   
    48B5  mov word ptr [0x3fec], ax                   
    48B8  mov word ptr [0x3fea], ax                   
    48BB  mov ax, cx                                  
    48BD  mov word ptr [0x3fe2], ax                   
    48C0  mov dx, 0x14                                
    48C3  imul dx                                     
    48C5  add ax, 0xc                                 
    48C8  mov word ptr [0x3fde], ax                   
    48CB  mov ax, word ptr [0x3fe4]                   
    48CE  mov cx, 0x12                                
    48D1  imul cx                                     
    48D3  add ax, 0x12                                
    48D6  mov cx, 1                                   
    48D9  push ax                                     
    48DA  push word ptr [0x3fde]                      
    48DE  push bx                                     
    48DF  mov word ptr [0x3fe0], ax                   
    48E2  mov word ptr [0x3ff4], cx                   
    48E6  mov word ptr [0x4002], cx                   
    48EA  mov word ptr [0x3ff2], cx                   
    48EE  mov word ptr [0x400a], bx                   
    48F2  mov word ptr [0x3ff0], bx                   
    48F6  mov word ptr [0x3fe8], bx                   
    48FA  mov word ptr [0x3fe6], bx                   
    48FE  mov word ptr [0x3fee], bx                   
    4902  call sub_07B1                               
    4905  mov sp, bp                                  
    4907  mov word ptr [0x3ff6], 1                    
    490D  xor ax, ax                                  
    490F  mov word ptr [0x4016], ax                   
    4912  mov word ptr [0x4012], ax                   
    4915  mov word ptr [0x4010], ax                   
    4918  mov word ptr [0x663], ax                    
    491B  mov word ptr [0x4000], ax                   
    491E  mov word ptr [0x3ff8], ax                   
    4921  add sp, 2                                   
    4924  pop bp                                      
    4925  ret                                         

;----------------------------------------------------------------------------
sub_4926:
    4926  push bp                                     
    4927  mov bp, sp                                  
    4929  xor ax, ax                                  
    492B  push ax                                     
    492C  call sub_07D3                               
    492F  mov sp, bp                                  
    4931  mov word ptr [0x3ff4], 0                    
    4937  pop bp                                      
    4938  ret                                         

;----------------------------------------------------------------------------
sub_4939:
    4939  push bp                                     
    493A  sub sp, 2                                   
    493D  mov bp, sp                                  
    493F  cmp word ptr [0x4000], 0                    
    4944  je L_494B                                   
    4946  call sub_4E66                               
    4949  jmp L_494E                                  
L_494B:
    494B  call sub_4A3E                               
L_494E:
    494E  cmp word ptr [0x3ff4], 0                    
    4953  je L_499B                                   
    4955  cmp word ptr [0x3ff2], 0                    
    495A  je L_4998                                   
    495C  cmp word ptr [0x3ff0], 0                    
    4961  je L_4993                                   
    4963  cmp word ptr [0x3ff6], 0                    
    4968  je L_4976                                   
    496A  cmp word ptr [0x3ff8], 0                    
    496F  jne L_4976                                  
    4971  xor ax, ax                                  
    4973  inc ax                                      
    4974  jmp L_4978                                  
L_4976:
    4976  xor ax, ax                                  
L_4978:
    4978  push ax                                     
    4979  push word ptr [0x3fe0]                      
    497D  push word ptr [0x3fde]                      
    4981  push word ptr [0x3fea]                      
    4985  call sub_263F                               
    4988  mov sp, bp                                  
    498A  call sub_8A32                               
    498D  dec word ptr [0x3ff0]                       
    4991  jmp L_499B                                  
L_4993:
    4993  call sub_4F07                               
    4996  jmp L_499B                                  
L_4998:
    4998  call sub_5218                               
L_499B:
    499B  cmp word ptr [0x4012], 0                    
    49A0  je L_4A11                                   
    49A2  cmp word ptr [0x3ff2], 0                    
    49A7  je L_4A11                                   
    49A9  mov ax, word ptr [0x400e]                   
    49AC  test ax, ax                                 
    49AE  je L_4A02                                   
    49B0  dec ax                                      
    49B1  mov word ptr [0x400e], ax                   
    49B4  cmp word ptr [0x400c], 0                    
    49B9  jne L_49C0                                  
    49BB  cmp ax, 0x14                                
    49BE  jge L_4A11                                  
L_49C0:
    49C0  dec word ptr [0x400c]                       
    49C4  mov ax, word ptr [0x400e]                   
    49C7  and ax, 1                                   
    49CA  je L_49D9                                   
    49CC  int 0xf1                                    
    49CE  push ax                                     
    49CF  call sub_054B                               
    49D2  mov sp, bp                                  
    49D4  call sub_7646                               
    49D7  jmp L_49E5                                  
L_49D9:
    49D9  mov ax, 1                                   
    49DC  push ax                                     
    49DD  call sub_054B                               
    49E0  mov sp, bp                                  
    49E2  call sub_7646                               
L_49E5:
    49E5  cmp word ptr [0x400c], 0                    
    49EA  jne L_4A11                                  
    49EC  xor ax, ax                                  
    49EE  push ax                                     
    49EF  call sub_7A70                               
    49F2  mov sp, bp                                  
    49F4  call sub_7651                               
    49F7  mov ax, 1                                   
    49FA  push ax                                     
    49FB  call sub_054B                               
    49FE  mov sp, bp                                  
    4A00  jmp L_4A11                                  
L_4A02:
    4A02  call sub_5562                               
    4A05  call sub_7651                               
    4A08  mov ax, 1                                   
    4A0B  push ax                                     
    4A0C  call sub_7A70                               
    4A0F  mov sp, bp                                  
L_4A11:
    4A11  cmp word ptr [0x4012], 0                    
    4A16  je L_4A2E                                   
    4A18  cmp word ptr [0x3ff2], 0                    
    4A1D  jne L_4A2E                                  
    4A1F  call sub_5562                               
    4A22  call sub_7651                               
    4A25  mov ax, 1                                   
    4A28  push ax                                     
    4A29  call sub_7A70                               
    4A2C  mov sp, bp                                  
L_4A2E:
    4A2E  mov ax, word ptr [0x4016]                   
    4A31  test ax, ax                                 
    4A33  jle L_4A39                                  
    4A35  dec word ptr [0x4016]                       
L_4A39:
    4A39  add sp, 2                                   
    4A3C  pop bp                                      
    4A3D  ret                                         

;----------------------------------------------------------------------------
sub_4A3E:
    4A3E  push bp                                     
    4A3F  sub sp, 0xe                                 
    4A42  mov bp, sp                                  
    4A44  cmp word ptr [0x3ff6], 0                    
    4A49  jne L_4A4E                                  
    4A4B  jmp L_4B14                                  
L_4A4E:
    4A4E  mov ax, word ptr [0x3ff8]                   
    4A51  test ax, ax                                 
    4A53  je L_4A5C                                   
    4A55  dec word ptr [0x3ff8]                       
    4A59  jmp L_4E61                                  
L_4A5C:
    4A5C  call sub_5DD8                               
    4A5F  test ax, ax                                 
    4A61  jne L_4A66                                  
    4A63  jmp L_4E61                                  
L_4A66:
    4A66  call sub_5660                               
    4A69  test ax, ax                                 
    4A6B  jne L_4A70                                  
    4A6D  jmp L_4E61                                  
L_4A70:
    4A70  call sub_8A8D                               
    4A73  mov bx, 3                                   
    4A76  imul bx                                     
    4A78  add ax, 0x3c                                
    4A7B  mov word ptr [0x3ff6], 0                    
    4A81  mov word ptr [0x3ff8], ax                   
    4A84  mov ax, word ptr [0x3fee]                   
    4A87  jmp L_4AE9                                  
L_4A89:
    4A89  mov ax, word ptr [0x3fde]                   
    4A8C  add ax, 8                                   
    4A8F  mov bx, word ptr [0x3fe0]                   
    4A93  add bx, 4                                   
    4A96  mov word ptr [0x3ffa], ax                   
    4A99  mov word ptr [0x3ffc], bx                   
    4A9D  jmp L_4AF7                                  
L_4A9F:
    4A9F  mov ax, word ptr [0x3fde]                   
    4AA2  mov bx, word ptr [0x3fe0]                   
    4AA6  add bx, 4                                   
    4AA9  mov word ptr [0x3ffa], ax                   
    4AAC  mov word ptr [0x3ffc], bx                   
    4AB0  jmp L_4AF7                                  
L_4AB2:
    4AB2  mov ax, word ptr [0x3fde]                   
    4AB5  add ax, 4                                   
    4AB8  mov bx, word ptr [0x3fe0]                   
    4ABC  mov word ptr [0x3ffa], ax                   
    4ABF  mov word ptr [0x3ffc], bx                   
    4AC3  jmp L_4AF7                                  
L_4AC5:
    4AC5  mov ax, word ptr [0x3fde]                   
    4AC8  add ax, 4                                   
    4ACB  mov bx, word ptr [0x3fe0]                   
    4ACF  add bx, 8                                   
    4AD2  mov word ptr [0x3ffa], ax                   
    4AD5  mov word ptr [0x3ffc], bx                   
    4AD9  jmp L_4AF7                                  
          ; jump table (switch at 4AF2, values 0..6, default L_4AF7)
          ;   case 0 -> L_4A89
          ;   case 1 -> L_4AF7
          ;   case 2 -> L_4AB2
          ;   case 3 -> L_4AF7
          ;   case 4 -> L_4A9F
          ;   case 5 -> L_4AF7
          ;   case 6 -> L_4AC5
L_4AE9:
    4AE9  mov si, ax                                  
    4AEB  cmp si, 7                                   
    4AEE  jae L_4AF7                                  
    4AF0  shl si, 1                                   
    4AF2  jmp word ptr cs:[si + 0x4adb]               
L_4AF7:
    4AF7  mov ax, word ptr [0x3fee]                   
    4AFA  push word ptr [0x3ffc]                      
    4AFE  push word ptr [0x3ffa]                      
    4B02  mov bx, 0xf                                 
    4B05  push bx                                     
    4B06  mov word ptr [0x3ffe], ax                   
    4B09  call sub_07B1                               
    4B0C  mov sp, bp                                  
    4B0E  call sub_7571                               
    4B11  jmp L_4E61                                  
L_4B14:
    4B14  mov ax, word ptr [0x3ffe]                   
    4B17  jmp L_4CE2                                  
L_4B1A:
    4B1A  add word ptr [0x3ffa], 8                    
    4B1F  mov ax, word ptr [0x3ffc]                   
    4B22  add ax, 4                                   
    4B25  push ax                                     
    4B26  push word ptr [0x3ffa]                      
    4B2A  call sub_56A6                               
    4B2D  mov sp, bp                                  
    4B2F  mov bx, word ptr [0x3ffa]                   
    4B33  add bx, 4                                   
    4B36  mov cx, word ptr [0x3ffc]                   
    4B3A  add cx, 4                                   
    4B3D  push cx                                     
    4B3E  push bx                                     
    4B3F  mov word ptr [bp + 0xc], ax                 
    4B42  call sub_56A6                               
    4B45  mov sp, bp                                  
    4B47  or word ptr [bp + 0xc], ax                  
    4B4A  jmp L_4CF0                                  
L_4B4D:
    4B4D  sub word ptr [0x3ffa], 8                    
    4B52  mov ax, word ptr [0x3ffc]                   
    4B55  add ax, 4                                   
    4B58  push ax                                     
    4B59  push word ptr [0x3ffa]                      
    4B5D  call sub_56A6                               
    4B60  mov sp, bp                                  
    4B62  mov bx, word ptr [0x3ffa]                   
    4B66  add bx, 4                                   
    4B69  mov cx, word ptr [0x3ffc]                   
    4B6D  add cx, 4                                   
    4B70  push cx                                     
    4B71  push bx                                     
    4B72  mov word ptr [bp + 0xc], ax                 
    4B75  call sub_56A6                               
    4B78  mov sp, bp                                  
    4B7A  or word ptr [bp + 0xc], ax                  
    4B7D  jmp L_4CF0                                  
L_4B80:
    4B80  sub word ptr [0x3ffc], 7                    
    4B85  mov ax, word ptr [0x3ffa]                   
    4B88  add ax, 4                                   
    4B8B  push word ptr [0x3ffc]                      
    4B8F  push ax                                     
    4B90  call sub_56A6                               
    4B93  mov sp, bp                                  
    4B95  and ax, 0xc0                                
    4B98  mov bx, word ptr [0x3ffa]                   
    4B9C  add bx, 4                                   
    4B9F  mov cx, word ptr [0x3ffc]                   
    4BA3  inc cx                                      
    4BA4  push cx                                     
    4BA5  push bx                                     
    4BA6  mov word ptr [bp + 0xc], ax                 
    4BA9  call sub_56A6                               
    4BAC  mov sp, bp                                  
    4BAE  and ax, 0xc0                                
    4BB1  or word ptr [bp + 0xc], ax                  
    4BB4  mov ax, word ptr [0x3ffa]                   
    4BB7  add ax, 4                                   
    4BBA  mov bx, word ptr [0x3ffc]                   
    4BBE  inc bx                                      
    4BBF  inc bx                                      
    4BC0  push bx                                     
    4BC1  push ax                                     
    4BC2  call sub_56A6                               
    4BC5  mov sp, bp                                  
    4BC7  and ax, 0xc0                                
    4BCA  or word ptr [bp + 0xc], ax                  
    4BCD  mov ax, word ptr [0x3ffa]                   
    4BD0  add ax, 4                                   
    4BD3  mov bx, word ptr [0x3ffc]                   
    4BD7  add bx, 3                                   
    4BDA  push bx                                     
    4BDB  push ax                                     
    4BDC  call sub_56A6                               
    4BDF  mov sp, bp                                  
    4BE1  and ax, 0xc0                                
    4BE4  or word ptr [bp + 0xc], ax                  
    4BE7  mov ax, word ptr [0x3ffa]                   
    4BEA  add ax, 4                                   
    4BED  mov bx, word ptr [0x3ffc]                   
    4BF1  add bx, 4                                   
    4BF4  push bx                                     
    4BF5  push ax                                     
    4BF6  call sub_56A6                               
    4BF9  mov sp, bp                                  
    4BFB  and ax, 0xc0                                
    4BFE  or word ptr [bp + 0xc], ax                  
    4C01  mov ax, word ptr [0x3ffa]                   
    4C04  add ax, 4                                   
    4C07  mov bx, word ptr [0x3ffc]                   
    4C0B  add bx, 5                                   
    4C0E  push bx                                     
    4C0F  push ax                                     
    4C10  call sub_56A6                               
    4C13  mov sp, bp                                  
    4C15  and ax, 0xc0                                
    4C18  or word ptr [bp + 0xc], ax                  
    4C1B  mov ax, word ptr [0x3ffa]                   
    4C1E  add ax, 4                                   
    4C21  mov bx, word ptr [0x3ffc]                   
    4C25  add bx, 6                                   
    4C28  push bx                                     
    4C29  push ax                                     
    4C2A  call sub_56A6                               
    4C2D  mov sp, bp                                  
    4C2F  and ax, 0xc0                                
    4C32  or word ptr [bp + 0xc], ax                  
    4C35  jmp L_4CF0                                  
L_4C38:
    4C38  add word ptr [0x3ffc], 7                    
    4C3D  push word ptr [0x3ffc]                      
    4C41  push word ptr [0x3ffa]                      
    4C45  call sub_56A6                               
    4C48  mov sp, bp                                  
    4C4A  and ax, 3                                   
    4C4D  mov bx, word ptr [0x3ffc]                   
    4C51  inc bx                                      
    4C52  push bx                                     
    4C53  push word ptr [0x3ffa]                      
    4C57  mov word ptr [bp + 0xc], ax                 
    4C5A  call sub_56A6                               
    4C5D  mov sp, bp                                  
    4C5F  and ax, 3                                   
    4C62  or word ptr [bp + 0xc], ax                  
    4C65  mov ax, word ptr [0x3ffc]                   
    4C68  inc ax                                      
    4C69  inc ax                                      
    4C6A  push ax                                     
    4C6B  push word ptr [0x3ffa]                      
    4C6F  call sub_56A6                               
    4C72  mov sp, bp                                  
    4C74  and ax, 3                                   
    4C77  or word ptr [bp + 0xc], ax                  
    4C7A  mov ax, word ptr [0x3ffc]                   
    4C7D  add ax, 3                                   
    4C80  push ax                                     
    4C81  push word ptr [0x3ffa]                      
    4C85  call sub_56A6                               
    4C88  mov sp, bp                                  
    4C8A  and ax, 3                                   
    4C8D  or word ptr [bp + 0xc], ax                  
    4C90  mov ax, word ptr [0x3ffc]                   
    4C93  add ax, 4                                   
    4C96  push ax                                     
    4C97  push word ptr [0x3ffa]                      
    4C9B  call sub_56A6                               
    4C9E  mov sp, bp                                  
    4CA0  and ax, 3                                   
    4CA3  or word ptr [bp + 0xc], ax                  
    4CA6  mov ax, word ptr [0x3ffc]                   
    4CA9  add ax, 5                                   
    4CAC  push ax                                     
    4CAD  push word ptr [0x3ffa]                      
    4CB1  call sub_56A6                               
    4CB4  mov sp, bp                                  
    4CB6  and ax, 3                                   
    4CB9  or word ptr [bp + 0xc], ax                  
    4CBC  mov ax, word ptr [0x3ffc]                   
    4CBF  add ax, 6                                   
    4CC2  push ax                                     
    4CC3  push word ptr [0x3ffa]                      
    4CC7  call sub_56A6                               
    4CCA  mov sp, bp                                  
    4CCC  and ax, 3                                   
    4CCF  or word ptr [bp + 0xc], ax                  
    4CD2  jmp L_4CF0                                  
          ; jump table (switch at 4CEB, values 0..6, default L_4CF0)
          ;   case 0 -> L_4B1A
          ;   case 1 -> L_4CF0
          ;   case 2 -> L_4B80
          ;   case 3 -> L_4CF0
          ;   case 4 -> L_4B4D
          ;   case 5 -> L_4CF0
          ;   case 6 -> L_4C38
L_4CE2:
    4CE2  mov si, ax                                  
    4CE4  cmp si, 7                                   
    4CE7  jae L_4CF0                                  
    4CE9  shl si, 1                                   
    4CEB  jmp word ptr cs:[si + 0x4cd4]               
L_4CF0:
    4CF0  xor ax, ax                                  
    4CF2  push ax                                     
    4CF3  push word ptr [0x3ffc]                      
    4CF7  push word ptr [0x3ffa]                      
    4CFB  call sub_24C6                               
    4CFE  mov sp, bp                                  
    4D00  mov word ptr [bp + 6], ax                   
    4D03  call sub_8A32                               
    4D06  mov ax, word ptr [bp + 6]                   
    4D09  and ax, 0x3f00                              
    4D0C  je L_4D3F                                   
    4D0E  mov word ptr [bp + 8], 0x100                
    4D13  mov word ptr [bp + 0xa], 0                  
L_4D18:
    4D18  cmp word ptr [bp + 0xa], 6                  
    4D1C  jge L_4D3F                                  
    4D1E  mov ax, word ptr [bp + 6]                   
    4D21  and ax, word ptr [bp + 8]                   
    4D24  je L_4D37                                   
    4D26  push word ptr [bp + 0xa]                    
    4D29  call sub_39A9                               
    4D2C  mov sp, bp                                  
    4D2E  call sub_689F                               
    4D31  mov word ptr [0x4000], 1                    
L_4D37:
    4D37  shl word ptr [bp + 8], 1                    
    4D3A  inc word ptr [bp + 0xa]                     
    4D3D  jmp L_4D18                                  
L_4D3F:
    4D3F  mov ax, word ptr [bp + 6]                   
    4D42  and ax, 0x40fe                              
    4D45  je L_4D4D                                   
    4D47  mov word ptr [0x4000], 1                    
L_4D4D:
    4D4D  mov ax, word ptr [0x3ffe]                   
    4D50  jmp L_4E53                                  
L_4D53:
    4D53  cmp word ptr [0x3ffa], 0x128                
    4D59  jle L_4D64                                  
    4D5B  mov word ptr [0x4000], 1                    
    4D61  jmp L_4E61                                  
L_4D64:
    4D64  cmp word ptr [bp + 0xc], 0                  
    4D68  jne L_4D6D                                  
    4D6A  jmp L_4E61                                  
L_4D6D:
    4D6D  cmp word ptr [bp + 6], 0                    
    4D71  je L_4D76                                   
    4D73  jmp L_4E61                                  
L_4D76:
    4D76  mov word ptr [0x4000], 1                    
    4D7C  sub word ptr [0x3ffa], 8                    
    4D81  xor ax, ax                                  
    4D83  push ax                                     
    4D84  push word ptr [0x3ffc]                      
    4D88  push word ptr [0x3ffa]                      
    4D8C  call sub_24C6                               
    4D8F  mov sp, bp                                  
    4D91  jmp L_4E61                                  
L_4D94:
    4D94  cmp word ptr [0x3ffa], 0x10                 
    4D99  jge L_4DA4                                  
    4D9B  mov word ptr [0x4000], 1                    
    4DA1  jmp L_4E61                                  
L_4DA4:
    4DA4  cmp word ptr [bp + 0xc], 0                  
    4DA8  jne L_4DAD                                  
    4DAA  jmp L_4E61                                  
L_4DAD:
    4DAD  cmp word ptr [bp + 6], 0                    
    4DB1  je L_4DB6                                   
    4DB3  jmp L_4E61                                  
L_4DB6:
    4DB6  mov word ptr [0x4000], 1                    
    4DBC  add word ptr [0x3ffa], 8                    
    4DC1  xor ax, ax                                  
    4DC3  push ax                                     
    4DC4  push word ptr [0x3ffc]                      
    4DC8  push word ptr [0x3ffa]                      
    4DCC  call sub_24C6                               
    4DCF  mov sp, bp                                  
    4DD1  jmp L_4E61                                  
L_4DD4:
    4DD4  cmp word ptr [0x3ffc], 0x15                 
    4DD9  jge L_4DE3                                  
    4DDB  mov word ptr [0x4000], 1                    
    4DE1  jmp L_4E61                                  
L_4DE3:
    4DE3  cmp word ptr [bp + 0xc], 0                  
    4DE7  je L_4E61                                   
    4DE9  cmp word ptr [bp + 6], 0                    
    4DED  jne L_4E61                                  
    4DEF  mov word ptr [0x4000], 1                    
    4DF5  add word ptr [0x3ffc], 7                    
    4DFA  xor ax, ax                                  
    4DFC  push ax                                     
    4DFD  push word ptr [0x3ffc]                      
    4E01  push word ptr [0x3ffa]                      
    4E05  call sub_24C6                               
    4E08  mov sp, bp                                  
    4E0A  jmp L_4E61                                  
L_4E0C:
    4E0C  cmp word ptr [0x3ffc], 0xb7                 
    4E12  jle L_4E1C                                  
    4E14  mov word ptr [0x4000], 1                    
    4E1A  jmp L_4E61                                  
L_4E1C:
    4E1C  cmp word ptr [bp + 0xc], 0                  
    4E20  je L_4E61                                   
    4E22  cmp word ptr [bp + 6], 0                    
    4E26  jne L_4E61                                  
    4E28  mov word ptr [0x4000], 1                    
    4E2E  sub word ptr [0x3ffc], 7                    
    4E33  xor ax, ax                                  
    4E35  push ax                                     
    4E36  push word ptr [0x3ffc]                      
    4E3A  push word ptr [0x3ffa]                      
    4E3E  call sub_24C6                               
    4E41  mov sp, bp                                  
    4E43  jmp L_4E61                                  
          ; jump table (switch at 4E5C, values 0..6, default L_4E61)
          ;   case 0 -> L_4D53
          ;   case 1 -> L_4E61
          ;   case 2 -> L_4DD4
          ;   case 3 -> L_4E61
          ;   case 4 -> L_4D94
          ;   case 5 -> L_4E61
          ;   case 6 -> L_4E0C
L_4E53:
    4E53  mov si, ax                                  
    4E55  cmp si, 7                                   
    4E58  jae L_4E61                                  
    4E5A  shl si, 1                                   
    4E5C  jmp word ptr cs:[si + 0x4e45]               
L_4E61:
    4E61  add sp, 0xe                                 
    4E64  pop bp                                      
    4E65  ret                                         

;----------------------------------------------------------------------------
sub_4E66:
    4E66  push bp                                     
    4E67  mov bp, sp                                  
    4E69  mov ax, word ptr [0x4000]                   
    4E6C  jmp L_4ED0                                  
L_4E6E:
    4E6E  call sub_75E6                               
    4E71  mov ax, 1                                   
    4E74  push ax                                     
    4E75  push word ptr [0x3ffc]                      
    4E79  push word ptr [0x3ffa]                      
    4E7D  call sub_24C6                               
    4E80  mov sp, bp                                  
    4E82  call sub_8A32                               
    4E85  mov word ptr [0x4000], 2                    
    4E8B  jmp L_4EE1                                  
L_4E8D:
    4E8D  mov ax, 2                                   
    4E90  push ax                                     
    4E91  push word ptr [0x3ffc]                      
    4E95  push word ptr [0x3ffa]                      
    4E99  call sub_24C6                               
    4E9C  mov sp, bp                                  
    4E9E  call sub_8A32                               
    4EA1  mov word ptr [0x4000], 3                    
    4EA7  jmp L_4EE1                                  
L_4EA9:
    4EA9  mov ax, 3                                   
    4EAC  push ax                                     
    4EAD  push word ptr [0x3ffc]                      
    4EB1  push word ptr [0x3ffa]                      
    4EB5  call sub_24C6                               
    4EB8  mov sp, bp                                  
    4EBA  call sub_8A32                               
    4EBD  mov word ptr [0x4000], 4                    
    4EC3  jmp L_4EE1                                  
L_4EC5:
    4EC5  call sub_4EE3                               
    4EC8  mov word ptr [0x4000], 0                    
    4ECE  jmp L_4EE1                                  
L_4ED0:
    4ED0  cmp ax, 3                                   
    4ED3  je L_4EA9                                   
    4ED5  cmp ax, 2                                   
    4ED8  je L_4E8D                                   
    4EDA  cmp ax, 1                                   
    4EDD  je L_4E6E                                   
    4EDF  jmp L_4EC5                                  
L_4EE1:
    4EE1  pop bp                                      
    4EE2  ret                                         

;----------------------------------------------------------------------------
sub_4EE3:
    4EE3  push bp                                     
    4EE4  sub sp, 2                                   
    4EE7  mov bp, sp                                  
    4EE9  cmp word ptr [0x3ff6], 0                    
    4EEE  jne L_4F02                                  
    4EF0  mov word ptr [0x3ff6], 1                    
    4EF6  mov ax, 0xf                                 
    4EF9  push ax                                     
    4EFA  call sub_07D3                               
    4EFD  mov sp, bp                                  
    4EFF  call sub_7582                               
L_4F02:
    4F02  add sp, 2                                   
    4F05  pop bp                                      
    4F06  ret                                         

;----------------------------------------------------------------------------
sub_4F07:
    4F07  push bp                                     
    4F08  sub sp, 0x1a                                
    4F0B  mov bp, sp                                  
    4F0D  call sub_5BB9                               
    4F10  call sub_5D71                               
    4F13  mov word ptr [bp + 0xe], ax                 
    4F16  jmp L_4F4E                                  
L_4F18:
    4F18  mov word ptr [0x3fec], 2                    
    4F1E  jmp L_4F5E                                  
L_4F20:
    4F20  mov word ptr [0x3fec], 6                    
    4F26  jmp L_4F5E                                  
L_4F28:
    4F28  mov word ptr [0x3fec], 0                    
    4F2E  jmp L_4F5E                                  
L_4F30:
    4F30  mov word ptr [0x3fec], 4                    
    4F36  jmp L_4F5E                                  
L_4F38:
    4F38  mov word ptr [0x3fec], 0xffff               
    4F3E  jmp L_4F5E                                  
          ; jump table (switch at 4F57, values 0..6, default L_4F5C)
          ;   case 0 -> L_4F28
          ;   case 1 -> L_4F5C
          ;   case 2 -> L_4F18
          ;   case 3 -> L_4F5C
          ;   case 4 -> L_4F30
          ;   case 5 -> L_4F5C
          ;   case 6 -> L_4F20
L_4F4E:
    4F4E  mov si, ax                                  
    4F50  cmp si, 7                                   
    4F53  jae L_4F5C                                  
    4F55  shl si, 1                                   
    4F57  jmp word ptr cs:[si + 0x4f40]               
L_4F5C:
    4F5C  jmp L_4F38                                  
L_4F5E:
    4F5E  cmp word ptr [0x3fe6], 0                    
    4F63  jne L_4F7B                                  
    4F65  mov ax, word ptr [0x3fec]                   
    4F68  cmp ax, 2                                   
    4F6B  je L_4F72                                   
    4F6D  cmp ax, 6                                   
    4F70  jne L_4F7B                                  
L_4F72:
    4F72  mov ax, word ptr [0x3fec]                   
    4F75  mov word ptr [0x3fee], ax                   
    4F78  mov word ptr [0x3fea], ax                   
L_4F7B:
    4F7B  cmp word ptr [0x3fe8], 0                    
    4F80  jne L_4F97                                  
    4F82  mov ax, word ptr [0x3fec]                   
    4F85  cmp ax, 4                                   
    4F88  je L_4F8E                                   
    4F8A  test ax, ax                                 
    4F8C  jne L_4F97                                  
L_4F8E:
    4F8E  mov ax, word ptr [0x3fec]                   
    4F91  mov word ptr [0x3fee], ax                   
    4F94  mov word ptr [0x3fea], ax                   
L_4F97:
    4F97  cmp word ptr [bp + 0xe], -1                 
    4F9B  jne L_4FA5                                  
    4F9D  mov word ptr [0x3fea], 0xffff               
    4FA3  jmp L_4FAB                                  
L_4FA5:
    4FA5  mov ax, word ptr [0x3fee]                   
    4FA8  mov word ptr [0x3fea], ax                   
L_4FAB:
    4FAB  cmp word ptr [0x3fde], 0x124                
    4FB1  jne L_4FBA                                  
    4FB3  cmp word ptr [0x3fea], 0                    
    4FB8  je L_4FE5                                   
L_4FBA:
    4FBA  cmp word ptr [0x3fde], 0xc                  
    4FBF  jne L_4FC8                                  
    4FC1  cmp word ptr [0x3fea], 4                    
    4FC6  je L_4FE5                                   
L_4FC8:
    4FC8  cmp word ptr [0x3fe0], 0xb4                 
    4FCE  jne L_4FD7                                  
    4FD0  cmp word ptr [0x3fea], 6                    
    4FD5  je L_4FE5                                   
L_4FD7:
    4FD7  cmp word ptr [0x3fe0], 0x12                 
    4FDC  jne L_4FEB                                  
    4FDE  cmp word ptr [0x3fea], 2                    
    4FE3  jne L_4FEB                                  
L_4FE5:
    4FE5  mov word ptr [0x3fea], 0xffff               
L_4FEB:
    4FEB  mov ax, word ptr [0x3fde]                   
    4FEE  mov bx, word ptr [0x3fe0]                   
    4FF2  cmp word ptr [0x3fea], -1                   
    4FF7  mov word ptr [bp + 0x12], ax                
    4FFA  mov word ptr [bp + 0x14], bx                
    4FFD  je L_500A                                   
    4FFF  push word ptr [0x3fea]                      
    5003  push bx                                     
    5004  push ax                                     
    5005  call sub_6DFE                               
    5008  mov sp, bp                                  
L_500A:
    500A  mov ax, word ptr [0x3fea]                   
    500D  jmp L_506D                                  
L_500F:
    500F  push word ptr [0x3fe0]                      
    5013  push word ptr [0x3fde]                      
    5017  call sub_21CC                               
    501A  mov sp, bp                                  
    501C  add word ptr [0x3fde], 4                    
    5021  jmp L_507B                                  
L_5023:
    5023  push word ptr [0x3fe0]                      
    5027  push word ptr [0x3fde]                      
    502B  call sub_2214                               
    502E  mov sp, bp                                  
    5030  sub word ptr [0x3fde], 4                    
    5035  jmp L_507B                                  
L_5037:
    5037  push word ptr [0x3fe0]                      
    503B  push word ptr [0x3fde]                      
    503F  call sub_225C                               
    5042  mov sp, bp                                  
    5044  sub word ptr [0x3fe0], 3                    
    5049  jmp L_507B                                  
L_504B:
    504B  push word ptr [0x3fe0]                      
    504F  push word ptr [0x3fde]                      
    5053  call sub_22A2                               
    5056  mov sp, bp                                  
    5058  add word ptr [0x3fe0], 3                    
    505D  jmp L_507B                                  
          ; jump table (switch at 5076, values 0..6, default L_507B)
          ;   case 0 -> L_500F
          ;   case 1 -> L_507B
          ;   case 2 -> L_5037
          ;   case 3 -> L_507B
          ;   case 4 -> L_5023
          ;   case 5 -> L_507B
          ;   case 6 -> L_504B
L_506D:
    506D  mov si, ax                                  
    506F  cmp si, 7                                   
    5072  jae L_507B                                  
    5074  shl si, 1                                   
    5076  jmp word ptr cs:[si + 0x505f]               
L_507B:
    507B  mov ax, word ptr [0x3fde]                   
    507E  sub ax, 0xc                                 
    5081  mov word ptr [bp], ax                       
    5084  mov bx, 0x14                                
    5087  cdq                                         
    5088  idiv bx                                     
    508A  mov bx, word ptr [0x3fe0]                   
    508E  sub bx, 0x12                                
    5091  mov word ptr [bp + 2], ax                   
    5094  mov ax, bx                                  
    5096  mov word ptr [bp + 4], ax                   
    5099  mov cx, 0x12                                
    509C  cdq                                         
    509D  idiv cx                                     
    509F  mov word ptr [bp + 6], ax                   
    50A2  mov ax, word ptr [bp]                       
    50A5  mov cx, 0x14                                
    50A8  cdq                                         
    50A9  idiv cx                                     
    50AB  mov word ptr [bp + 8], dx                   
    50AE  mov ax, bx                                  
    50B0  mov cx, 0x12                                
    50B3  cdq                                         
    50B4  idiv cx                                     
    50B6  push word ptr [0x3fea]                      
    50BA  push dx                                     
    50BB  push word ptr [bp + 8]                      
    50BE  push word ptr [bp + 6]                      
    50C1  push word ptr [bp + 2]                      
    50C4  call sub_57F1                               
    50C7  mov sp, bp                                  
    50C9  mov word ptr [bp + 0x10], ax                
    50CC  test ax, ax                                 
    50CE  je L_50E5                                   
    50D0  call sub_68AD                               
    50D3  call sub_76CC                               
    50D6  push word ptr [0x4016]                      
    50DA  call sub_76F7                               
    50DD  mov sp, bp                                  
    50DF  mov word ptr [0x4016], 9                    
L_50E5:
    50E5  cmp word ptr [0x3ff6], 0                    
    50EA  je L_50F8                                   
    50EC  cmp word ptr [0x3ff8], 0                    
    50F1  jne L_50F8                                  
    50F3  xor ax, ax                                  
    50F5  inc ax                                      
    50F6  jmp L_50FA                                  
L_50F8:
    50F8  xor ax, ax                                  
L_50FA:
    50FA  push ax                                     
    50FB  push word ptr [0x3fe0]                      
    50FF  push word ptr [0x3fde]                      
    5103  push word ptr [0x3fee]                      
    5107  call sub_263F                               
    510A  mov sp, bp                                  
    510C  mov word ptr [bp + 0x10], ax                
    510F  call sub_8A32                               
    5112  mov ax, word ptr [bp + 0x10]                
    5115  and ax, 0xfe                                
    5118  mov word ptr [bp], ax                       
    511B  call sub_4774                               
    511E  mov bx, word ptr [bp]                       
    5121  and bx, ax                                  
    5123  je L_51A0                                   
    5125  mov ax, word ptr [0x3fea]                   
    5128  test ax, ax                                 
    512A  je L_5131                                   
    512C  cmp ax, 4                                   
    512F  jne L_5146                                  
L_5131:
    5131  push word ptr [bp + 0x10]                   
    5134  push word ptr [0x3fea]                      
    5138  call sub_466C                               
    513B  mov sp, bp                                  
    513D  inc word ptr [0x3ff0]                       
    5141  mov word ptr [bp + 0x16], ax                
    5144  jmp L_5157                                  
L_5146:
    5146  push word ptr [bp + 0x10]                   
    5149  call sub_46B2                               
    514C  mov sp, bp                                  
    514E  test ax, ax                                 
    5150  jne L_5157                                  
    5152  mov word ptr [bp + 0x16], 0                 
L_5157:
    5157  cmp word ptr [bp + 0x16], 0                 
    515B  jne L_51A0                                  
    515D  mov ax, word ptr [bp + 0x12]                
    5160  mov bx, word ptr [bp + 0x14]                
    5163  mov word ptr [0x3fde], ax                   
    5166  mov word ptr [0x3fe0], bx                   
    516A  cmp word ptr [0x3ff6], 0                    
    516F  je L_517D                                   
    5171  cmp word ptr [0x3ff8], 0                    
    5176  jne L_517D                                  
    5178  xor ax, ax                                  
    517A  inc ax                                      
    517B  jmp L_517F                                  
L_517D:
    517D  xor ax, ax                                  
L_517F:
    517F  push ax                                     
    5180  push word ptr [0x3fe0]                      
    5184  push word ptr [0x3fde]                      
    5188  push word ptr [0x3fea]                      
    518C  call sub_263F                               
    518F  mov sp, bp                                  
    5191  call sub_8A32                               
    5194  push word ptr [0x3fea]                      
    5198  call sub_55BD                               
    519B  mov sp, bp                                  
    519D  mov word ptr [0x3fee], ax                   
L_51A0:
    51A0  mov ax, word ptr [bp + 0x10]                
    51A3  and ax, 0x3f00                              
    51A6  je L_51CB                                   
    51A8  call sub_55B5                               
    51AB  test ax, ax                                 
    51AD  je L_51CB                                   
    51AF  push word ptr [bp + 0x10]                   
    51B2  call sub_3A40                               
    51B5  mov sp, bp                                  
    51B7  mov word ptr [bp + 0x18], ax                
L_51BA:
    51BA  cmp word ptr [bp + 0x18], 0                 
    51BE  je L_51CB                                   
    51C0  call sub_7891                               
    51C3  call sub_5598                               
    51C6  dec word ptr [bp + 0x18]                    
    51C9  jmp L_51BA                                  
L_51CB:
    51CB  mov ax, word ptr [bp + 0x10]                
    51CE  and ax, 0x4000                              
    51D1  je L_51D9                                   
    51D3  call sub_68D7                               
    51D6  call sub_5528                               
L_51D9:
    51D9  mov ax, word ptr [0x3fde]                   
    51DC  sub ax, 0xc                                 
    51DF  mov word ptr [bp], ax                       
    51E2  mov bx, 0x14                                
    51E5  cdq                                         
    51E6  idiv bx                                     
    51E8  mov word ptr [0x3fe2], ax                   
    51EB  mov ax, word ptr [bp]                       
    51EE  cdq                                         
    51EF  idiv bx                                     
    51F1  mov bx, word ptr [0x3fe0]                   
    51F5  sub bx, 0x12                                
    51F8  mov word ptr [0x3fe6], dx                   
    51FC  mov ax, bx                                  
    51FE  mov word ptr [bp], ax                       
    5201  mov cx, 0x12                                
    5204  cdq                                         
    5205  idiv cx                                     
    5207  mov word ptr [0x3fe4], ax                   
    520A  mov ax, bx                                  
    520C  cdq                                         
    520D  idiv cx                                     
    520F  mov word ptr [0x3fe8], dx                   
    5213  add sp, 0x1a                                
    5216  pop bp                                      
    5217  ret                                         

;----------------------------------------------------------------------------
sub_5218:
    5218  push bp                                     
    5219  sub sp, 4                                   
    521C  mov bp, sp                                  
    521E  mov ax, word ptr [0x4002]                   
    5221  jmp L_54F8                                  
L_5224:
    5224  push word ptr [0x4004]                      
    5228  call sub_4730                               
    522B  mov sp, bp                                  
    522D  add ax, 6                                   
    5230  cmp ax, word ptr [0x3fe0]                   
    5234  jle L_5245                                  
    5236  push word ptr [0x4004]                      
    523A  call sub_4730                               
    523D  mov sp, bp                                  
    523F  add ax, 6                                   
    5242  mov word ptr [0x3fe0], ax                   
L_5245:
    5245  xor ax, ax                                  
    5247  push ax                                     
    5248  push word ptr [0x3fe0]                      
    524C  push word ptr [0x3fde]                      
    5250  mov ax, 0xf                                 
    5253  push ax                                     
    5254  call sub_263F                               
    5257  mov sp, bp                                  
    5259  call sub_8A32                               
    525C  push word ptr [0x4004]                      
    5260  call sub_4749                               
    5263  mov sp, bp                                  
    5265  inc ax                                      
    5266  je L_526B                                   
    5268  jmp L_550B                                  
L_526B:
    526B  call sub_7933                               
    526E  mov word ptr [0x4008], 5                    
    5274  mov word ptr [0x4002], 2                    
    527A  mov word ptr [0x4006], 0                    
    5280  sub word ptr [0x3fe0], 6                    
    5285  jmp L_550B                                  
L_5288:
    5288  mov ax, word ptr [0x4008]                   
    528B  test ax, ax                                 
    528D  je L_5296                                   
    528F  dec word ptr [0x4008]                       
    5293  jmp L_550B                                  
L_5296:
    5296  mov ax, word ptr [0x4006]                   
    5299  jmp L_538D                                  
L_529C:
    529C  mov ax, 2                                   
    529F  push ax                                     
    52A0  call sub_7A70                               
    52A3  mov sp, bp                                  
    52A5  xor ax, ax                                  
    52A7  push ax                                     
    52A8  push word ptr [0x3fe0]                      
    52AC  push word ptr [0x3fde]                      
    52B0  mov ax, 0xe                                 
    52B3  push ax                                     
    52B4  call sub_263F                               
    52B7  mov sp, bp                                  
    52B9  mov word ptr [bp + 2], ax                   
    52BC  call sub_8A32                               
    52BF  mov ax, word ptr [bp + 2]                   
    52C2  and ax, 0x3f00                              
    52C5  je L_52CF                                   
    52C7  push word ptr [bp + 2]                      
    52CA  call sub_3A40                               
    52CD  mov sp, bp                                  
L_52CF:
    52CF  mov word ptr [0x4006], 1                    
    52D5  mov word ptr [0x4008], 2                    
    52DB  jmp L_550B                                  
L_52DE:
    52DE  xor ax, ax                                  
    52E0  push ax                                     
    52E1  push word ptr [0x3fe0]                      
    52E5  push word ptr [0x3fde]                      
    52E9  mov ax, 0xd                                 
    52EC  push ax                                     
    52ED  call sub_263F                               
    52F0  mov sp, bp                                  
    52F2  call sub_8A32                               
    52F5  mov ax, 2                                   
    52F8  mov word ptr [0x4008], ax                   
    52FB  mov word ptr [0x4006], ax                   
    52FE  jmp L_550B                                  
L_5301:
    5301  xor ax, ax                                  
    5303  push ax                                     
    5304  push word ptr [0x3fe0]                      
    5308  push word ptr [0x3fde]                      
    530C  mov ax, 0xc                                 
    530F  push ax                                     
    5310  call sub_263F                               
    5313  mov sp, bp                                  
    5315  call sub_8A32                               
    5318  mov word ptr [0x4006], 3                    
    531E  mov word ptr [0x4008], 2                    
    5324  jmp L_550B                                  
L_5327:
    5327  xor ax, ax                                  
    5329  push ax                                     
    532A  push word ptr [0x3fe0]                      
    532E  push word ptr [0x3fde]                      
    5332  mov ax, 0xb                                 
    5335  push ax                                     
    5336  call sub_263F                               
    5339  mov sp, bp                                  
    533B  call sub_8A32                               
    533E  mov word ptr [0x4006], 4                    
    5344  mov word ptr [0x4008], 2                    
    534A  jmp L_550B                                  
L_534D:
    534D  xor ax, ax                                  
    534F  push ax                                     
    5350  push word ptr [0x3fe0]                      
    5354  push word ptr [0x3fde]                      
    5358  mov ax, 0xa                                 
    535B  push ax                                     
    535C  call sub_263F                               
    535F  mov sp, bp                                  
    5361  call sub_8A32                               
    5364  mov word ptr [0x4002], 4                    
    536A  cmp word ptr [0x669], 0                     
    536F  je L_537A                                   
    5371  mov word ptr [0x4008], 0x3c                 
    5377  jmp L_550B                                  
L_537A:
    537A  mov word ptr [0x4008], 0xa                  
    5380  jmp L_550B                                  
          ; jump table (switch at 5396, values 0..4, default L_539B)
          ;   case 0 -> L_529C
          ;   case 1 -> L_52DE
          ;   case 2 -> L_5301
          ;   case 3 -> L_5327
          ;   case 4 -> L_534D
L_538D:
    538D  mov si, ax                                  
    538F  cmp si, 5                                   
    5392  jae L_539B                                  
    5394  shl si, 1                                   
    5396  jmp word ptr cs:[si + 0x5383]               
L_539B:
    539B  jmp L_550B                                  
L_539E:
    539E  xor ax, ax                                  
    53A0  mov word ptr [0x4002], 5                    
    53A6  mov word ptr [0x4006], ax                   
    53A9  mov word ptr [0x4008], ax                   
    53AC  jmp L_550B                                  
L_53AF:
    53AF  mov ax, word ptr [0x4006]                   
    53B2  jmp L_54C6                                  
L_53B5:
    53B5  mov ax, word ptr [0x3fe0]                   
    53B8  sub ax, 3                                   
    53BB  xor bx, bx                                  
    53BD  push bx                                     
    53BE  push ax                                     
    53BF  push word ptr [0x3fde]                      
    53C3  mov ax, 0xf                                 
    53C6  push ax                                     
    53C7  call sub_263F                               
    53CA  mov sp, bp                                  
    53CC  call sub_8A32                               
    53CF  mov word ptr [0x4006], 1                    
    53D5  call sub_7933                               
    53D8  jmp L_550B                                  
L_53DB:
    53DB  mov ax, word ptr [0x3fe0]                   
    53DE  sub ax, 5                                   
    53E1  xor bx, bx                                  
    53E3  push bx                                     
    53E4  push ax                                     
    53E5  push word ptr [0x3fde]                      
    53E9  mov ax, 0xf                                 
    53EC  push ax                                     
    53ED  call sub_263F                               
    53F0  mov sp, bp                                  
    53F2  call sub_8A32                               
    53F5  mov word ptr [0x4006], 2                    
    53FB  jmp L_550B                                  
L_53FE:
    53FE  mov ax, word ptr [0x3fe0]                   
    5401  sub ax, 6                                   
    5404  xor bx, bx                                  
    5406  push bx                                     
    5407  push ax                                     
    5408  push word ptr [0x3fde]                      
    540C  mov ax, 0xf                                 
    540F  push ax                                     
    5410  call sub_263F                               
    5413  mov sp, bp                                  
    5415  call sub_8A32                               
    5418  mov word ptr [0x4006], 3                    
    541E  jmp L_550B                                  
L_5421:
    5421  mov ax, word ptr [0x3fe0]                   
    5424  sub ax, 6                                   
    5427  xor bx, bx                                  
    5429  push bx                                     
    542A  push ax                                     
    542B  push word ptr [0x3fde]                      
    542F  mov ax, 0xf                                 
    5432  push ax                                     
    5433  call sub_263F                               
    5436  mov sp, bp                                  
    5438  call sub_8A32                               
    543B  mov word ptr [0x4006], 4                    
    5441  jmp L_550B                                  
L_5444:
    5444  mov ax, word ptr [0x3fe0]                   
    5447  sub ax, 5                                   
    544A  xor bx, bx                                  
    544C  push bx                                     
    544D  push ax                                     
    544E  push word ptr [0x3fde]                      
    5452  mov ax, 0xf                                 
    5455  push ax                                     
    5456  call sub_263F                               
    5459  mov sp, bp                                  
    545B  call sub_8A32                               
    545E  mov word ptr [0x4006], 5                    
    5464  jmp L_550B                                  
L_5467:
    5467  mov ax, word ptr [0x3fe0]                   
    546A  sub ax, 3                                   
    546D  xor bx, bx                                  
    546F  push bx                                     
    5470  push ax                                     
    5471  push word ptr [0x3fde]                      
    5475  mov ax, 0xf                                 
    5478  push ax                                     
    5479  call sub_263F                               
    547C  mov sp, bp                                  
    547E  call sub_8A32                               
    5481  mov word ptr [0x4006], 6                    
    5487  jmp L_550B                                  
L_548A:
    548A  xor ax, ax                                  
    548C  push ax                                     
    548D  push word ptr [0x3fe0]                      
    5491  push word ptr [0x3fde]                      
    5495  mov ax, 0xf                                 
    5498  push ax                                     
    5499  call sub_263F                               
    549C  mov sp, bp                                  
    549E  call sub_7A63                               
    54A1  call sub_8A32                               
    54A4  mov word ptr [0x4008], 5                    
    54AA  mov word ptr [0x4006], 0                    
    54B0  mov word ptr [0x4002], 2                    
    54B6  jmp L_550B                                  
          ; jump table (switch at 54CF, values 0..6, default L_54D4)
          ;   case 0 -> L_53B5
          ;   case 1 -> L_53DB
          ;   case 2 -> L_53FE
          ;   case 3 -> L_5421
          ;   case 4 -> L_5444
          ;   case 5 -> L_5467
          ;   case 6 -> L_548A
L_54C6:
    54C6  mov si, ax                                  
    54C8  cmp si, 7                                   
    54CB  jae L_54D4                                  
    54CD  shl si, 1                                   
    54CF  jmp word ptr cs:[si + 0x54b8]               
L_54D4:
    54D4  jmp L_550B                                  
L_54D6:
    54D6  mov ax, word ptr [0x4008]                   
    54D9  test ax, ax                                 
    54DB  je L_54E3                                   
    54DD  dec word ptr [0x4008]                       
    54E1  jmp L_550B                                  
L_54E3:
    54E3  mov ax, 1                                   
    54E6  push ax                                     
    54E7  call sub_8B2A                               
    54EA  mov sp, bp                                  
    54EC  jmp L_550B                                  
          ; jump table (switch at 5506, values 1..5, default L_550B)
          ;   case 1 -> L_5224
          ;   case 2 -> L_5288
          ;   case 3 -> L_539E
          ;   case 4 -> L_54D6
          ;   case 5 -> L_53AF
L_54F8:
    54F8  mov si, ax                                  
    54FA  sub si, 1                                   
    54FD  jb L_550B                                   
    54FF  cmp si, 5                                   
    5502  jae L_550B                                  
    5504  shl si, 1                                   
    5506  jmp word ptr cs:[si + 0x54ee]               
L_550B:
    550B  add sp, 4                                   
    550E  pop bp                                      
    550F  ret                                         

;----------------------------------------------------------------------------
sub_5510:
    5510  push bp                                     
    5511  mov bp, sp                                  
    5513  mov word ptr [0x4010], 1                    
    5519  mov ax, 0x12                                
    551C  push ax                                     
    551D  mov ax, 0x124                               
    5520  push ax                                     
    5521  call sub_260E                               
    5524  mov sp, bp                                  
    5526  pop bp                                      
    5527  ret                                         

;----------------------------------------------------------------------------
sub_5528:
    5528  push bp                                     
    5529  sub sp, 2                                   
    552C  mov bp, sp                                  
    552E  mov word ptr [0x4012], 1                    
    5534  call sub_5575                               
    5537  mov ax, 1                                   
    553A  push ax                                     
    553B  call sub_054B                               
    553E  mov sp, bp                                  
    5540  call sub_8A8D                               
    5543  mov bx, 0x14                                
    5546  imul bx                                     
    5548  mov bx, 0xfa                                
    554B  sub bx, ax                                  
    554D  mov word ptr [0x400c], 0x14                 
    5553  mov word ptr [0x4014], 1                    
    5559  mov word ptr [0x400e], bx                   
    555D  add sp, 2                                   
    5560  pop bp                                      
    5561  ret                                         

;----------------------------------------------------------------------------
sub_5562:
    5562  push bp                                     
    5563  mov bp, sp                                  
    5565  mov word ptr [0x4012], 0                    
    556B  xor ax, ax                                  
    556D  push ax                                     
    556E  call sub_054B                               
    5571  mov sp, bp                                  
    5573  pop bp                                      
    5574  ret                                         

;----------------------------------------------------------------------------
sub_5575:
    5575  push bp                                     
    5576  mov bp, sp                                  
    5578  cmp word ptr [0x4010], 0                    
    557D  je L_558E                                   
    557F  mov word ptr [0x4010], 0                    
    5585  mov ax, 0xe                                 
    5588  push ax                                     
    5589  call sub_07D3                               
    558C  mov sp, bp                                  
L_558E:
    558E  xor ax, ax                                  
    5590  push ax                                     
    5591  call sub_054B                               
    5594  mov sp, bp                                  
    5596  pop bp                                      
    5597  ret                                         

;----------------------------------------------------------------------------
sub_5598:
    5598  push bp                                     
    5599  sub sp, 2                                   
    559C  mov bp, sp                                  
    559E  mov ax, word ptr [0x4014]                   
    55A1  mov bx, 0xc8                                
    55A4  imul bx                                     
    55A6  push ax                                     
    55A7  call sub_5FA1                               
    55AA  mov sp, bp                                  
    55AC  shl word ptr [0x4014], 1                    
    55B0  add sp, 2                                   
    55B3  pop bp                                      
    55B4  ret                                         

;----------------------------------------------------------------------------
sub_55B5:
    55B5  push bp                                     
    55B6  mov bp, sp                                  
    55B8  mov ax, word ptr [0x4012]                   
    55BB  pop bp                                      
    55BC  ret                                         

;----------------------------------------------------------------------------
sub_55BD:
    55BD  push bp                                     
    55BE  mov bp, sp                                  
    55C0  mov ax, word ptr [bp + 4]                   
    55C3  jmp L_55EF                                  
L_55C5:
    55C5  mov word ptr [bp + 4], 4                    
    55CA  jmp L_55FD                                  
L_55CC:
    55CC  mov word ptr [bp + 4], 0                    
    55D1  jmp L_55FD                                  
L_55D3:
    55D3  mov word ptr [bp + 4], 6                    
    55D8  jmp L_55FD                                  
L_55DA:
    55DA  mov word ptr [bp + 4], 2                    
    55DF  jmp L_55FD                                  
          ; jump table (switch at 55F8, values 0..6, default L_55FD)
          ;   case 0 -> L_55C5
          ;   case 1 -> L_55FD
          ;   case 2 -> L_55D3
          ;   case 3 -> L_55FD
          ;   case 4 -> L_55CC
          ;   case 5 -> L_55FD
          ;   case 6 -> L_55DA
L_55EF:
    55EF  mov si, ax                                  
    55F1  cmp si, 7                                   
    55F4  jae L_55FD                                  
    55F6  shl si, 1                                   
    55F8  jmp word ptr cs:[si + 0x55e1]               
L_55FD:
    55FD  mov ax, word ptr [bp + 4]                   
    5600  pop bp                                      
    5601  ret                                         

;----------------------------------------------------------------------------
sub_5602:
    5602  push bp                                     
    5603  sub sp, 4                                   
    5606  mov bp, sp                                  
    5608  mov ax, word ptr [0x3fea]                   
    560B  cmp ax, 2                                   
    560E  je L_5615                                   
    5610  cmp ax, 6                                   
    5613  jne L_5649                                  
L_5615:
    5615  mov ax, word ptr [0x3fde]                   
    5618  sub ax, 0xc                                 
    561B  mov bx, 0x14                                
    561E  cdq                                         
    561F  idiv bx                                     
    5621  cmp ax, word ptr [bp + 8]                   
    5624  jne L_5649                                  
    5626  mov ax, word ptr [0x3fe0]                   
    5629  sub ax, 0x12                                
    562C  mov bx, 0x12                                
    562F  cdq                                         
    5630  idiv bx                                     
    5632  mov bx, word ptr [bp + 0xa]                 
    5635  cmp bx, ax                                  
    5637  mov word ptr [bp], ax                       
    563A  je L_5641                                   
    563C  inc ax                                      
    563D  cmp ax, bx                                  
    563F  jne L_5649                                  
L_5641:
    5641  mov ax, 1                                   
    5644  add sp, 4                                   
    5647  pop bp                                      
    5648  ret                                         
L_5649:
    5649  xor ax, ax                                  
    564B  add sp, 4                                   
    564E  pop bp                                      
    564F  ret                                         

;----------------------------------------------------------------------------
sub_5650:
    5650  push bp                                     
    5651  mov bp, sp                                  
    5653  mov ax, word ptr [0x3fde]                   
    5656  pop bp                                      
    5657  ret                                         

;----------------------------------------------------------------------------
sub_5658:
    5658  push bp                                     
    5659  mov bp, sp                                  
    565B  mov ax, word ptr [0x3fe0]                   
    565E  pop bp                                      
    565F  ret                                         

;----------------------------------------------------------------------------
sub_5660:
    5660  push bp                                     
    5661  mov bp, sp                                  
    5663  mov ax, word ptr [0x3ff2]                   
    5666  pop bp                                      
    5667  ret                                         

;----------------------------------------------------------------------------
sub_5668:
    5668  push bp                                     
    5669  sub sp, 2                                   
    566C  mov bp, sp                                  
    566E  mov ax, word ptr [0x4002]                   
    5671  cmp ax, 2                                   
    5674  je L_5696                                   
    5676  cmp ax, 4                                   
    5679  je L_5696                                   
    567B  cmp ax, 3                                   
    567E  je L_5696                                   
    5680  call sub_7A63                               
    5683  mov word ptr [0x3ff2], 0                    
    5689  mov ax, word ptr [bp + 6]                   
    568C  mov bx, word ptr [bp + 8]                   
    568F  mov word ptr [0x4002], ax                   
    5692  mov word ptr [0x4004], bx                   
L_5696:
    5696  add sp, 2                                   
    5699  pop bp                                      
    569A  ret                                         

;----------------------------------------------------------------------------
sub_569B:
    569B  push bp                                     
    569C  mov bp, sp                                  
    569E  mov word ptr [0x3ff0], 0                    
    56A4  pop bp                                      
    56A5  ret                                         

;----------------------------------------------------------------------------
sub_56A6:
    56A6  push bp                                     
    56A7  sub sp, 6                                   
    56AA  mov bp, sp                                  
    56AC  mov ax, word ptr [bp + 0xc]                 
    56AF  and ax, 0xfe                                
    56B2  mov bx, 0x28                                
    56B5  imul bx                                     
    56B7  mov bx, word ptr [bp + 0xc]                 
    56BA  and bx, 1                                   
    56BE  mov word ptr [bp + 2], ax                   
    56C1  je L_56C8                                   
    56C3  add word ptr [bp + 2], 0x2000               
L_56C8:
    56C8  mov ax, word ptr [bp + 0xa]                 
    56CB  sar ax, 1                                   
    56CD  sar ax, 1                                   
    56CF  add word ptr [bp + 2], ax                   
    56D2  mov word ptr [0x674], 0xb800                
    56D8  push word ptr [bp + 2]                      
    56DB  call sub_117B                               
    56DE  mov sp, bp                                  
    56E0  mov word ptr [bp + 4], ax                   
    56E3  add sp, 6                                   
    56E6  pop bp                                      
    56E7  ret                                         

;----------------------------------------------------------------------------
sub_56E8:
    56E8  push bp                                     
    56E9  sub sp, 0xa                                 
    56EC  mov bp, sp                                  
    56EE  call sub_8B45                               
    56F1  test ax, ax                                 
    56F3  jne L_56FD                                  
    56F5  mov word ptr [0x40ae], 1                    
    56FB  jmp L_5703                                  
L_56FD:
    56FD  mov word ptr [0x40ae], 2                    
L_5703:
    5703  mov word ptr [bp + 6], 0                    
L_5708:
    5708  cmp word ptr [bp + 6], 0xf                  
    570C  jge L_5772                                  
    570E  mov word ptr [bp + 8], 0                    
L_5713:
    5713  cmp word ptr [bp + 8], 0xa                  
    5717  jge L_576D                                  
    5719  call sub_8A65                               
    571C  push ax                                     
    571D  push word ptr [bp + 8]                      
    5720  push word ptr [bp + 6]                      
    5723  call sub_8001                               
    5726  mov sp, bp                                  
    5728  cmp ax, 0x43                                
    572B  jne L_574A                                  
    572D  mov ax, word ptr [bp + 8]                   
    5730  mov bx, 0xf                                 
    5733  imul bx                                     
    5735  mov bx, ax                                  
    5737  add bx, word ptr [bp + 6]                   
    573A  mov al, byte ptr [bx + 0x4018]              
    573E  xor ah, ah                                  
    5740  or ax, word ptr [0x40ae]                    
    5744  mov byte ptr [bx + 0x4018], al              
    5748  jmp L_5768                                  
L_574A:
    574A  mov ax, word ptr [bp + 8]                   
    574D  mov bx, 0xf                                 
    5750  imul bx                                     
    5752  mov bx, ax                                  
    5754  add bx, word ptr [bp + 6]                   
    5757  mov ax, word ptr [0x40ae]                   
    575A  not ax                                      
    575C  mov cl, byte ptr [bx + 0x4018]              
    5760  xor ch, ch                                  
    5762  and cx, ax                                  
    5764  mov byte ptr [bx + 0x4018], cl              
L_5768:
    5768  inc word ptr [bp + 8]                       
    576B  jmp L_5713                                  
L_576D:
    576D  inc word ptr [bp + 6]                       
    5770  jmp L_5708                                  
L_5772:
    5772  add sp, 0xa                                 
    5775  pop bp                                      
    5776  ret                                         

;----------------------------------------------------------------------------
sub_5777:
    5777  push bp                                     
    5778  sub sp, 8                                   
    577B  mov bp, sp                                  
    577D  call sub_8B45                               
    5780  test ax, ax                                 
    5782  jne L_578C                                  
    5784  mov word ptr [0x40ae], 1                    
    578A  jmp L_5792                                  
L_578C:
    578C  mov word ptr [0x40ae], 2                    
L_5792:
    5792  mov word ptr [bp + 4], 0                    
L_5797:
    5797  cmp word ptr [bp + 4], 0xf                  
    579B  jge L_57EC                                  
    579D  mov word ptr [bp + 6], 0                    
L_57A2:
    57A2  mov ax, word ptr [bp + 6]                   
    57A5  cmp ax, 0xa                                 
    57A8  jge L_57E7                                  
    57AA  mov ax, 0xf                                 
    57AD  imul word ptr [bp + 6]                      
    57B0  mov si, ax                                  
    57B2  mov ax, word ptr [bp + 4]                   
    57B5  add si, ax                                  
    57B7  mov bl, byte ptr [si + 0x4018]              
    57BB  xor bh, bh                                  
    57BD  and bx, word ptr [0x40ae]                   
    57C1  je L_57E2                                   
    57C3  mov bx, 0x14                                
    57C6  imul bx                                     
    57C8  add ax, 0xc                                 
    57CB  mov word ptr [bp], ax                       
    57CE  mov ax, word ptr [bp + 6]                   
    57D1  mov bx, 0x12                                
    57D4  imul bx                                     
    57D6  add ax, 0x15                                
    57D9  push ax                                     
    57DA  push word ptr [bp]                          
    57DD  call sub_208A                               
    57E0  mov sp, bp                                  
L_57E2:
    57E2  inc word ptr [bp + 6]                       
    57E5  jmp L_57A2                                  
L_57E7:
    57E7  inc word ptr [bp + 4]                       
    57EA  jmp L_5797                                  
L_57EC:
    57EC  add sp, 8                                   
    57EF  pop bp                                      
    57F0  ret                                         

;----------------------------------------------------------------------------
sub_57F1:
    57F1  push bp                                     
    57F2  sub sp, 8                                   
    57F5  mov bp, sp                                  
    57F7  mov word ptr [bp + 6], 0                    
    57FC  mov ax, word ptr [bp + 0x14]                
    57FF  jmp L_5A7E                                  
L_5802:
    5802  cmp word ptr [bp + 0x10], 0                 
    5806  je L_580B                                   
    5808  inc word ptr [bp + 0xc]                     
L_580B:
    580B  mov ax, 0xf                                 
    580E  imul word ptr [bp + 0xe]                    
    5811  mov si, ax                                  
    5813  mov ax, word ptr [bp + 0xc]                 
    5816  add si, ax                                  
    5818  mov bl, byte ptr [si + 0x4018]              
    581C  xor bh, bh                                  
    581E  and bx, word ptr [0x40ae]                   
    5822  jne L_5827                                  
    5824  jmp L_5A8C                                  
L_5827:
    5827  cmp word ptr [bp + 0x10], 8                 
    582B  jne L_584F                                  
    582D  mov bx, 0x14                                
    5830  imul bx                                     
    5832  add ax, 0xc                                 
    5835  mov word ptr [bp], ax                       
    5838  mov ax, word ptr [bp + 0xe]                 
    583B  mov bx, 0x12                                
    583E  imul bx                                     
    5840  add ax, 0x15                                
    5843  push ax                                     
    5844  push word ptr [bp]                          
    5847  call sub_208A                               
    584A  mov sp, bp                                  
    584C  call sub_8A32                               
L_584F:
    584F  cmp word ptr [bp + 0x10], 0xc               
    5853  je L_5858                                   
    5855  jmp L_5A8C                                  
L_5858:
    5858  mov ax, word ptr [bp + 0xc]                 
    585B  mov bx, 0x14                                
    585E  imul bx                                     
    5860  add ax, 0xc                                 
    5863  mov word ptr [bp], ax                       
    5866  mov ax, word ptr [bp + 0xe]                 
    5869  mov bx, 0x12                                
    586C  imul bx                                     
    586E  add ax, 0x15                                
    5871  push ax                                     
    5872  push word ptr [bp]                          
    5875  call sub_20C0                               
    5878  mov sp, bp                                  
    587A  call sub_8A32                               
    587D  mov word ptr [bp + 6], 1                    
    5882  mov ax, word ptr [bp + 0xe]                 
    5885  mov bx, 0xf                                 
    5888  imul bx                                     
    588A  mov bx, ax                                  
    588C  add bx, word ptr [bp + 0xc]                 
    588F  mov ax, word ptr [0x40ae]                   
    5892  not ax                                      
    5894  mov cl, byte ptr [bx + 0x4018]              
    5898  xor ch, ch                                  
    589A  and cx, ax                                  
    589C  mov byte ptr [bx + 0x4018], cl              
    58A0  jmp L_5A8C                                  
L_58A3:
    58A3  mov ax, 0xf                                 
    58A6  imul word ptr [bp + 0xe]                    
    58A9  mov si, ax                                  
    58AB  mov ax, word ptr [bp + 0xc]                 
    58AE  add si, ax                                  
    58B0  mov bl, byte ptr [si + 0x4018]              
    58B4  xor bh, bh                                  
    58B6  and bx, word ptr [0x40ae]                   
    58BA  jne L_58BF                                  
    58BC  jmp L_5A8C                                  
L_58BF:
    58BF  cmp word ptr [bp + 0x10], 0x10              
    58C3  jne L_58E7                                  
    58C5  mov bx, 0x14                                
    58C8  imul bx                                     
    58CA  add ax, 0xc                                 
    58CD  mov word ptr [bp], ax                       
    58D0  mov ax, word ptr [bp + 0xe]                 
    58D3  mov bx, 0x12                                
    58D6  imul bx                                     
    58D8  add ax, 0x15                                
    58DB  push ax                                     
    58DC  push word ptr [bp]                          
    58DF  call sub_208A                               
    58E2  mov sp, bp                                  
    58E4  call sub_8A32                               
L_58E7:
    58E7  cmp word ptr [bp + 0x10], 0xc               
    58EB  je L_58F0                                   
    58ED  jmp L_5A8C                                  
L_58F0:
    58F0  mov ax, word ptr [bp + 0xc]                 
    58F3  mov bx, 0x14                                
    58F6  imul bx                                     
    58F8  add ax, 0xc                                 
    58FB  mov word ptr [bp], ax                       
    58FE  mov ax, word ptr [bp + 0xe]                 
    5901  mov bx, 0x12                                
    5904  imul bx                                     
    5906  add ax, 0x15                                
    5909  push ax                                     
    590A  push word ptr [bp]                          
    590D  call sub_20C0                               
    5910  mov sp, bp                                  
    5912  call sub_8A32                               
    5915  mov word ptr [bp + 6], 1                    
    591A  mov ax, word ptr [bp + 0xe]                 
    591D  mov bx, 0xf                                 
    5920  imul bx                                     
    5922  mov bx, ax                                  
    5924  add bx, word ptr [bp + 0xc]                 
    5927  mov ax, word ptr [0x40ae]                   
    592A  not ax                                      
    592C  mov cl, byte ptr [bx + 0x4018]              
    5930  xor ch, ch                                  
    5932  and cx, ax                                  
    5934  mov byte ptr [bx + 0x4018], cl              
    5938  jmp L_5A8C                                  
L_593B:
    593B  mov ax, 0xf                                 
    593E  imul word ptr [bp + 0xe]                    
    5941  mov si, ax                                  
    5943  mov ax, word ptr [bp + 0xc]                 
    5946  add si, ax                                  
    5948  mov bl, byte ptr [si + 0x4018]              
    594C  xor bh, bh                                  
    594E  and bx, word ptr [0x40ae]                   
    5952  jne L_5957                                  
    5954  jmp L_5A8C                                  
L_5957:
    5957  cmp word ptr [bp + 0x12], 0xc               
    595B  jne L_597F                                  
    595D  mov bx, 0x14                                
    5960  imul bx                                     
    5962  add ax, 0xc                                 
    5965  mov word ptr [bp], ax                       
    5968  mov ax, word ptr [bp + 0xe]                 
    596B  mov bx, 0x12                                
    596E  imul bx                                     
    5970  add ax, 0x15                                
    5973  push ax                                     
    5974  push word ptr [bp]                          
    5977  call sub_208A                               
    597A  mov sp, bp                                  
    597C  call sub_8A32                               
L_597F:
    597F  cmp word ptr [bp + 0x12], 9                 
    5983  je L_5988                                   
    5985  jmp L_5A8C                                  
L_5988:
    5988  mov ax, word ptr [bp + 0xc]                 
    598B  mov bx, 0x14                                
    598E  imul bx                                     
    5990  add ax, 0xc                                 
    5993  mov word ptr [bp], ax                       
    5996  mov ax, word ptr [bp + 0xe]                 
    5999  mov bx, 0x12                                
    599C  imul bx                                     
    599E  add ax, 0x15                                
    59A1  push ax                                     
    59A2  push word ptr [bp]                          
    59A5  call sub_20C0                               
    59A8  mov sp, bp                                  
    59AA  call sub_8A32                               
    59AD  mov word ptr [bp + 6], 1                    
    59B2  mov ax, word ptr [bp + 0xe]                 
    59B5  mov bx, 0xf                                 
    59B8  imul bx                                     
    59BA  mov bx, ax                                  
    59BC  add bx, word ptr [bp + 0xc]                 
    59BF  mov ax, word ptr [0x40ae]                   
    59C2  not ax                                      
    59C4  mov cl, byte ptr [bx + 0x4018]              
    59C8  xor ch, ch                                  
    59CA  and cx, ax                                  
    59CC  mov byte ptr [bx + 0x4018], cl              
    59D0  jmp L_5A8C                                  
L_59D3:
    59D3  cmp word ptr [bp + 0x12], 0                 
    59D7  je L_59DC                                   
    59D9  inc word ptr [bp + 0xe]                     
L_59DC:
    59DC  mov ax, 0xf                                 
    59DF  imul word ptr [bp + 0xe]                    
    59E2  mov si, ax                                  
    59E4  mov ax, word ptr [bp + 0xc]                 
    59E7  add si, ax                                  
    59E9  mov bl, byte ptr [si + 0x4018]              
    59ED  xor bh, bh                                  
    59EF  and bx, word ptr [0x40ae]                   
    59F3  jne L_59F8                                  
    59F5  jmp L_5A8C                                  
L_59F8:
    59F8  cmp word ptr [bp + 0x12], 6                 
    59FC  jne L_5A20                                  
    59FE  mov bx, 0x14                                
    5A01  imul bx                                     
    5A03  add ax, 0xc                                 
    5A06  mov word ptr [bp], ax                       
    5A09  mov ax, word ptr [bp + 0xe]                 
    5A0C  mov bx, 0x12                                
    5A0F  imul bx                                     
    5A11  add ax, 0x15                                
    5A14  push ax                                     
    5A15  push word ptr [bp]                          
    5A18  call sub_208A                               
    5A1B  mov sp, bp                                  
    5A1D  call sub_8A32                               
L_5A20:
    5A20  cmp word ptr [bp + 0x12], 9                 
    5A24  jne L_5A8C                                  
    5A26  mov ax, word ptr [bp + 0xc]                 
    5A29  mov bx, 0x14                                
    5A2C  imul bx                                     
    5A2E  add ax, 0xc                                 
    5A31  mov word ptr [bp], ax                       
    5A34  mov ax, word ptr [bp + 0xe]                 
    5A37  mov bx, 0x12                                
    5A3A  imul bx                                     
    5A3C  add ax, 0x15                                
    5A3F  push ax                                     
    5A40  push word ptr [bp]                          
    5A43  call sub_20C0                               
    5A46  mov sp, bp                                  
    5A48  call sub_8A32                               
    5A4B  mov word ptr [bp + 6], 1                    
    5A50  mov ax, word ptr [bp + 0xe]                 
    5A53  mov bx, 0xf                                 
    5A56  imul bx                                     
    5A58  mov bx, ax                                  
    5A5A  add bx, word ptr [bp + 0xc]                 
    5A5D  mov ax, word ptr [0x40ae]                   
    5A60  not ax                                      
    5A62  mov cl, byte ptr [bx + 0x4018]              
    5A66  xor ch, ch                                  
    5A68  and cx, ax                                  
    5A6A  mov byte ptr [bx + 0x4018], cl              
    5A6E  jmp L_5A8C                                  
          ; jump table (switch at 5A87, values 0..6, default L_5A8C)
          ;   case 0 -> L_5802
          ;   case 1 -> L_5A8C
          ;   case 2 -> L_593B
          ;   case 3 -> L_5A8C
          ;   case 4 -> L_58A3
          ;   case 5 -> L_5A8C
          ;   case 6 -> L_59D3
L_5A7E:
    5A7E  mov si, ax                                  
    5A80  cmp si, 7                                   
    5A83  jae L_5A8C                                  
    5A85  shl si, 1                                   
    5A87  jmp word ptr cs:[si + 0x5a70]               
L_5A8C:
    5A8C  mov ax, word ptr [bp + 6]                   
    5A8F  add sp, 8                                   
    5A92  pop bp                                      
    5A93  ret                                         

;----------------------------------------------------------------------------
sub_5A94:
    5A94  push bp                                     
    5A95  sub sp, 8                                   
    5A98  mov bp, sp                                  
    5A9A  xor ax, ax                                  
    5A9C  mov word ptr [bp + 2], ax                   
    5A9F  mov word ptr [bp + 6], ax                   
L_5AA2:
    5AA2  cmp word ptr [bp + 2], 0xf                  
    5AA6  jge L_5AD8                                  
    5AA8  mov word ptr [bp + 4], 0                    
L_5AAD:
    5AAD  mov ax, word ptr [bp + 4]                   
    5AB0  cmp ax, 0xa                                 
    5AB3  jge L_5AD3                                  
    5AB5  mov bx, 0xf                                 
    5AB8  imul bx                                     
    5ABA  mov bx, ax                                  
    5ABC  add bx, word ptr [bp + 2]                   
    5ABF  mov al, byte ptr [bx + 0x4018]              
    5AC3  xor ah, ah                                  
    5AC5  and ax, word ptr [0x40ae]                   
    5AC9  je L_5ACE                                   
    5ACB  inc word ptr [bp + 6]                       
L_5ACE:
    5ACE  inc word ptr [bp + 4]                       
    5AD1  jmp L_5AAD                                  
L_5AD3:
    5AD3  inc word ptr [bp + 2]                       
    5AD6  jmp L_5AA2                                  
L_5AD8:
    5AD8  mov ax, word ptr [bp + 6]                   
    5ADB  add sp, 8                                   
    5ADE  pop bp                                      
    5ADF  ret                                         

;----------------------------------------------------------------------------
sub_5AE0:
    5AE0  push bp                                     
    5AE1  sub sp, 6                                   
    5AE4  mov bp, sp                                  
    5AE6  mov ax, 0xf                                 
    5AE9  imul word ptr [bp + 0xc]                    
    5AEC  mov si, ax                                  
    5AEE  mov bx, word ptr [bp + 0xa]                 
    5AF1  mov word ptr [bp], si                       
    5AF4  add si, bx                                  
    5AF6  mov cl, byte ptr [si + 0x4027]              
    5AFA  xor ch, ch                                  
    5AFC  mov dx, word ptr [0x40ae]                   
    5B00  and cx, dx                                  
    5B02  je L_5B3A                                   
    5B04  mov si, ax                                  
    5B06  add si, bx                                  
    5B08  not dx                                      
    5B0A  mov al, byte ptr [si + 0x4027]              
    5B0E  xor ah, ah                                  
    5B10  and ax, dx                                  
    5B12  mov byte ptr [si + 0x4027], al              
    5B16  mov ax, bx                                  
    5B18  mov cx, 0x14                                
    5B1B  imul cx                                     
    5B1D  add ax, 0xc                                 
    5B20  mov bx, word ptr [bp + 0xc]                 
    5B23  inc bx                                      
    5B24  mov word ptr [bp], ax                       
    5B27  mov ax, bx                                  
    5B29  mov cx, 0x12                                
    5B2C  imul cx                                     
    5B2E  add ax, 0x15                                
    5B31  push ax                                     
    5B32  push word ptr [bp]                          
    5B35  call sub_20C0                               
    5B38  mov sp, bp                                  
L_5B3A:
    5B3A  add sp, 6                                   
    5B3D  pop bp                                      
    5B3E  ret                                         

;----------------------------------------------------------------------------
sub_5B3F:
    5B3F  push bp                                     
    5B40  sub sp, 6                                   
    5B43  mov bp, sp                                  
    5B45  mov ax, 0xffff                              
    5B48  xor bx, bx                                  
    5B4A  mov word ptr [0x40ba], 1                    
    5B50  mov word ptr [0x65b], ax                    
    5B53  mov word ptr [0x659], ax                    
    5B56  mov word ptr [bp + 4], bx                   
    5B59  mov word ptr [0x40bc], bx                   
L_5B5D:
    5B5D  cmp word ptr [bp + 4], 0xa                  
    5B61  jge L_5BB4                                  
    5B63  xor ax, ax                                  
    5B65  push ax                                     
    5B66  mov ax, 0x201                               
    5B69  push ax                                     
    5B6A  call sub_8DE8                               
    5B6D  mov sp, bp                                  
    5B6F  mov ax, 0x201                               
    5B72  push ax                                     
    5B73  call sub_8DDD                               
    5B76  mov sp, bp                                  
    5B78  and ax, 3                                   
    5B7B  jne L_5B83                                  
    5B7D  mov word ptr [0x40ba], 0                    
L_5B83:
    5B83  mov word ptr [bp + 2], 0                    
L_5B88:
    5B88  mov ax, 0x201                               
    5B8B  push ax                                     
    5B8C  call sub_8DDD                               
    5B8F  mov sp, bp                                  
    5B91  and ax, 3                                   
    5B94  je L_5BA2                                   
    5B96  cmp word ptr [bp + 2], 0xff                 
    5B9B  jge L_5BA2                                  
    5B9D  inc word ptr [bp + 2]                       
    5BA0  jmp L_5B88                                  
L_5BA2:
    5BA2  cmp word ptr [bp + 2], 0xfa                 
    5BA7  jle L_5BAF                                  
    5BA9  mov word ptr [0x40ba], 0                    
L_5BAF:
    5BAF  inc word ptr [bp + 4]                       
    5BB2  jmp L_5B5D                                  
L_5BB4:
    5BB4  add sp, 6                                   
    5BB7  pop bp                                      
    5BB8  ret                                         

;----------------------------------------------------------------------------
sub_5BB9:
    5BB9  push bp                                     
    5BBA  sub sp, 4                                   
    5BBD  mov bp, sp                                  
    5BBF  mov ax, word ptr [0x65b]                    
    5BC2  mov bx, word ptr [0x659]                    
    5BC6  cmp bx, -1                                  
    5BC9  mov word ptr [0x40b0], ax                   
    5BCC  je L_5BD2                                   
    5BCE  mov word ptr [0x40b0], bx                   
L_5BD2:
    5BD2  mov word ptr [0x65b], 0xffff                
    5BD8  cmp word ptr [0x661], 0                     
    5BDD  jne L_5BE6                                  
    5BDF  cmp word ptr [0x663], 0                     
    5BE4  je L_5BEE                                   
L_5BE6:
    5BE6  mov word ptr [0x40bc], 1                    
    5BEC  jmp L_5BF4                                  
L_5BEE:
    5BEE  mov word ptr [0x40bc], 0                    
L_5BF4:
    5BF4  mov word ptr [0x663], 0                     
    5BFA  cmp word ptr [0x40ba], 0                    
    5BFF  je L_5C59                                   
    5C01  call sub_8A32                               
    5C04  call sub_8A32                               
    5C07  xor ax, ax                                  
    5C09  mov word ptr [bp + 2], ax                   
    5C0C  mov word ptr [0x40c0], ax                   
    5C0F  mov word ptr [0x40be], ax                   
L_5C12:
    5C12  cmp word ptr [bp + 2], 4                    
    5C16  jge L_5C2E                                  
    5C18  call sub_0DBB                               
    5C1B  mov ax, word ptr [0x66b]                    
    5C1E  add word ptr [0x40be], ax                   
    5C22  mov ax, word ptr [0x66d]                    
    5C25  add word ptr [0x40c0], ax                   
    5C29  inc word ptr [bp + 2]                       
    5C2C  jmp L_5C12                                  
L_5C2E:
    5C2E  mov ax, word ptr [0x40be]                   
    5C31  sar ax, 1                                   
    5C33  sar ax, 1                                   
    5C35  mov bx, word ptr [0x40c0]                   
    5C39  sar bx, 1                                   
    5C3B  sar bx, 1                                   
    5C3D  mov word ptr [0x66b], ax                    
    5C40  mov word ptr [0x66d], bx                    
    5C44  cmp word ptr [0x66f], 0                     
    5C49  je L_5C53                                   
    5C4B  mov word ptr [0x40bc], 1                    
    5C51  jmp L_5C59                                  
L_5C53:
    5C53  mov word ptr [0x40bc], 0                    
L_5C59:
    5C59  add sp, 4                                   
    5C5C  pop bp                                      
    5C5D  ret                                         

;----------------------------------------------------------------------------
sub_5C5E:
    5C5E  push bp                                     
    5C5F  sub sp, 8                                   
    5C62  mov bp, sp                                  
    5C64  mov word ptr [bp + 4], 0                    
    5C69  cmp word ptr [0x40ba], 0                    
    5C6E  je L_5C7F                                   
    5C70  call sub_0DBB                               
    5C73  cmp word ptr [0x66f], 0                     
    5C78  je L_5C7F                                   
    5C7A  mov word ptr [bp + 4], 1                    
L_5C7F:
    5C7F  mov al, byte ptr [0x658]                    
    5C82  xor ah, ah                                  
    5C84  test ax, ax                                 
    5C86  mov word ptr [bp], ax                       
    5C89  je L_5CA8                                   
    5C8B  and ax, 0x80                                
    5C8E  jne L_5CA8                                  
    5C90  mov al, byte ptr [0x658]                    
    5C93  xor ah, ah                                  
    5C95  dec ax                                      
    5C96  je L_5CA8                                   
    5C98  mov word ptr [bp + 4], 1                    
    5C9D  mov word ptr [0x40ba], 0                    
    5CA3  mov byte ptr [0x658], 0                     
L_5CA8:
    5CA8  cmp word ptr [bp + 4], 0                    
    5CAC  jne L_5CB5                                  
    5CAE  xor ax, ax                                  
    5CB0  add sp, 8                                   
    5CB3  pop bp                                      
    5CB4  ret                                         
L_5CB5:
    5CB5  cmp word ptr [0x40ba], 0                    
    5CBA  jne L_5CBF                                  
    5CBC  jmp L_5D69                                  
L_5CBF:
    5CBF  xor ax, ax                                  
    5CC1  mov word ptr [bp + 6], ax                   
    5CC4  mov word ptr [0x40c0], ax                   
    5CC7  mov word ptr [0x40be], ax                   
L_5CCA:
    5CCA  cmp word ptr [bp + 6], 0x32                 
    5CCE  jge L_5CE6                                  
    5CD0  call sub_0DBB                               
    5CD3  mov ax, word ptr [0x66b]                    
    5CD6  add word ptr [0x40be], ax                   
    5CDA  mov ax, word ptr [0x66d]                    
    5CDD  add word ptr [0x40c0], ax                   
    5CE1  inc word ptr [bp + 6]                       
    5CE4  jmp L_5CCA                                  
L_5CE6:
    5CE6  mov ax, word ptr [0x40be]                   
    5CE9  mov bx, 0x32                                
    5CEC  cdq                                         
    5CED  idiv bx                                     
    5CEF  mov word ptr [0x66b], ax                    
    5CF2  mov ax, word ptr [0x40c0]                   
    5CF5  cdq                                         
    5CF6  idiv bx                                     
    5CF8  mov bx, word ptr [0x66b]                    
    5CFC  sub bx, 0x23                                
    5CFF  mov word ptr [0x66d], ax                    
    5D02  mov word ptr [0x40b2], bx                   
    5D06  jge L_5D0E                                  
    5D08  mov word ptr [0x40b2], 0                    
L_5D0E:
    5D0E  add word ptr [0x40b2], 0xa                  
    5D13  mov ax, word ptr [0x66d]                    
    5D16  sub ax, 0x23                                
    5D19  mov word ptr [0x40b4], ax                   
    5D1C  jge L_5D24                                  
    5D1E  mov word ptr [0x40b4], 0                    
L_5D24:
    5D24  add word ptr [0x40b4], 0xa                  
    5D29  mov ax, word ptr [0x66b]                    
    5D2C  add ax, 0x23                                
    5D2F  cmp ax, 0xff                                
    5D32  mov word ptr [0x40b6], ax                   
    5D35  jle L_5D3D                                  
    5D37  mov word ptr [0x40b6], 0xff                 
L_5D3D:
    5D3D  sub word ptr [0x40b6], 0xa                  
    5D42  mov ax, word ptr [0x66d]                    
    5D45  add ax, 0x23                                
    5D48  cmp ax, 0xff                                
    5D4B  mov word ptr [0x40b8], ax                   
    5D4E  jle L_5D56                                  
    5D50  mov word ptr [0x40b8], 0xff                 
L_5D56:
    5D56  sub word ptr [0x40b8], 0xa                  
    5D5B  mov ax, word ptr [0x66b]                    
    5D5E  mov bx, word ptr [0x66d]                    
    5D62  mov word ptr [0x40be], ax                   
    5D65  mov word ptr [0x40c0], bx                   
L_5D69:
    5D69  mov ax, 1                                   
    5D6C  add sp, 8                                   
    5D6F  pop bp                                      
    5D70  ret                                         

;----------------------------------------------------------------------------
sub_5D71:
    5D71  push bp                                     
    5D72  sub sp, 4                                   
    5D75  mov bp, sp                                  
    5D77  mov ax, word ptr [0x40b0]                   
    5D7A  mov word ptr [bp + 2], ax                   
    5D7D  cmp word ptr [0x40ba], 0                    
    5D82  je L_5DD0                                   
    5D84  mov word ptr [bp + 2], 0xffff               
    5D89  mov ax, word ptr [0x66b]                    
    5D8C  cmp ax, word ptr [0x40b2]                   
    5D90  jge L_5D97                                  
    5D92  mov word ptr [bp + 2], 4                    
L_5D97:
    5D97  mov ax, word ptr [0x66b]                    
    5D9A  cmp ax, word ptr [0x40b6]                   
    5D9E  jle L_5DA5                                  
    5DA0  mov word ptr [bp + 2], 0                    
L_5DA5:
    5DA5  mov ax, word ptr [0x66b]                    
    5DA8  cmp ax, word ptr [0x40b2]                   
    5DAC  jl L_5DD0                                   
    5DAE  cmp ax, word ptr [0x40b6]                   
    5DB2  jg L_5DD0                                   
    5DB4  mov ax, word ptr [0x66d]                    
    5DB7  cmp ax, word ptr [0x40b4]                   
    5DBB  jge L_5DC2                                  
    5DBD  mov word ptr [bp + 2], 2                    
L_5DC2:
    5DC2  mov ax, word ptr [0x66d]                    
    5DC5  cmp ax, word ptr [0x40b8]                   
    5DC9  jle L_5DD0                                  
    5DCB  mov word ptr [bp + 2], 6                    
L_5DD0:
    5DD0  mov ax, word ptr [bp + 2]                   
    5DD3  add sp, 4                                   
    5DD6  pop bp                                      
    5DD7  ret                                         

;----------------------------------------------------------------------------
sub_5DD8:
    5DD8  push bp                                     
    5DD9  mov bp, sp                                  
    5DDB  mov ax, word ptr [0x40bc]                   
    5DDE  pop bp                                      
    5DDF  ret                                         

;----------------------------------------------------------------------------
sub_5DE0:
    5DE0  push bp                                     
    5DE1  mov bp, sp                                  
    5DE3  xor ax, ax                                  
    5DE5  push ax                                     
    5DE6  call sub_5FA1                               
    5DE9  mov sp, bp                                  
    5DEB  pop bp                                      
    5DEC  ret                                         

;----------------------------------------------------------------------------
sub_5DED:
    5DED  push bp                                     
    5DEE  sub sp, 0xc                                 
    5DF1  mov bp, sp                                  
    5DF3  call sub_028F                               
    5DF6  call sub_5EB1                               
    5DF9  mov ax, 1                                   
    5DFC  mov word ptr [bp + 8], ax                   
    5DFF  mov word ptr [bp + 6], ax                   
L_5E02:
    5E02  cmp word ptr [bp + 8], 0xb                  
    5E06  jge L_5E71                                  
    5E08  mov word ptr [bp + 0xa], 0                  
L_5E0D:
    5E0D  mov ax, word ptr [bp + 0xa]                 
    5E10  cmp ax, 3                                   
    5E13  jge L_5E31                                  
    5E15  mov bx, word ptr [bp + 8]                   
    5E18  shl bx, 1                                   
    5E1A  shl bx, 1                                   
    5E1C  add bx, ax                                  
    5E1E  mov si, word ptr [bp + 6]                   
    5E21  mov al, byte ptr [si + 0x46]                
    5E25  mov byte ptr [bx + 0x4134], al              
    5E29  inc word ptr [bp + 6]                       
    5E2C  inc word ptr [bp + 0xa]                     
    5E2F  jmp L_5E0D                                  
L_5E31:
    5E31  add word ptr [bp + 6], 2                    
    5E35  mov word ptr [bp + 0xa], 0                  
L_5E3A:
    5E3A  mov ax, word ptr [bp + 0xa]                 
    5E3D  cmp ax, 6                                   
    5E40  jge L_5E58                                  
    5E42  mov si, word ptr [bp + 6]                   
    5E45  mov al, byte ptr [si + 0x46]                
    5E49  mov di, word ptr [bp + 0xa]                 
    5E4C  mov byte ptr [di + 0x40d6], al              
    5E50  inc word ptr [bp + 6]                       
    5E53  inc word ptr [bp + 0xa]                     
    5E56  jmp L_5E3A                                  
L_5E58:
    5E58  mov ax, word ptr [bp + 8]                   
    5E5B  shl ax, 1                                   
    5E5D  shl ax, 1                                   
    5E5F  add ax, 0x4108                              
    5E62  push ax                                     
    5E63  mov ax, 0x40d6                              
    5E66  push ax                                     
    5E67  call sub_69C3                               
    5E6A  mov sp, bp                                  
    5E6C  inc word ptr [bp + 8]                       
    5E6F  jmp L_5E02                                  
L_5E71:
    5E71  mov al, byte ptr [0x46]                     
    5E74  xor ah, ah                                  
    5E76  cmp ax, 0x73                                
    5E79  je L_5EAC                                   
    5E7B  mov word ptr [bp + 4], 0                    
L_5E80:
    5E80  mov ax, word ptr [bp + 4]                   
    5E83  cmp ax, 0xb                                 
    5E86  jge L_5EAC                                  
    5E88  shl ax, 1                                   
    5E8A  shl ax, 1                                   
    5E8C  mov si, ax                                  
    5E8E  mov word ptr [si + 0x410a], 0               
    5E94  mov word ptr [si + 0x4108], 0               
    5E9A  add ax, 0x4134                              
    5E9D  mov bx, 0x4162                              ; "..."
    5EA0  push bx                                     
    5EA1  push ax                                     
    5EA2  call sub_8D2D                               
    5EA5  mov sp, bp                                  
    5EA7  inc word ptr [bp + 4]                       
    5EAA  jmp L_5E80                                  
L_5EAC:
    5EAC  add sp, 0xc                                 
    5EAF  pop bp                                      
    5EB0  ret                                         

;----------------------------------------------------------------------------
sub_5EB1:
    5EB1  push bp                                     
    5EB2  sub sp, 3                                   
    5EB5  mov bp, sp                                  
    5EB7  mov word ptr [0x674], 0x40                  
    5EBD  mov ax, 0x3f                                
    5EC0  push ax                                     
    5EC1  call sub_117B                               
    5EC4  mov sp, bp                                  
    5EC6  and ax, 0xf0                                
    5EC9  xor ah, ah                                  
    5ECB  push ax                                     
    5ECC  mov bx, 0x3f                                
    5ECF  push bx                                     
    5ED0  mov byte ptr [bp + 2], al                   
    5ED3  call sub_118F                               
    5ED6  mov sp, bp                                  
    5ED8  mov ax, 0xc                                 
    5EDB  push ax                                     
    5EDC  mov ax, 0x3f2                               
    5EDF  push ax                                     
    5EE0  call sub_8DE8                               
    5EE3  mov sp, bp                                  
    5EE5  add sp, 3                                   
    5EE8  pop bp                                      
    5EE9  ret                                         

;----------------------------------------------------------------------------
sub_5EEA:
    5EEA  push bp                                     
    5EEB  mov bp, sp                                  
    5EED  xor ax, ax                                  
    5EEF  xor bx, bx                                  
    5EF1  xor cx, cx                                  
    5EF3  mov dx, 0x3e8                               
    5EF6  mov word ptr [0x40cc], ax                   
    5EF9  mov word ptr [0x40c8], ax                   
    5EFC  mov word ptr [0x40c4], ax                   
    5EFF  mov word ptr [0x40d4], cx                   
    5F03  mov word ptr [0x40d0], cx                   
    5F07  mov word ptr [0x40d2], dx                   
    5F0B  mov word ptr [0x40ce], dx                   
    5F0F  mov word ptr [0x40ca], bx                   
    5F13  mov word ptr [0x40c6], bx                   
    5F17  mov word ptr [0x40c2], bx                   
    5F1B  pop bp                                      
    5F1C  ret                                         

;----------------------------------------------------------------------------
sub_5F1D:
    5F1D  push bp                                     
    5F1E  sub sp, 2                                   
    5F21  mov bp, sp                                  
    5F23  mov ax, word ptr [bp]                       
    5F26  mov word ptr [bp], ax                       
    5F29  add sp, 2                                   
    5F2C  pop bp                                      
    5F2D  ret                                         

;----------------------------------------------------------------------------
sub_5F2E:
    5F2E  push bp                                     
    5F2F  sub sp, 2                                   
    5F32  mov bp, sp                                  
    5F34  call sub_8B45                               
    5F37  test ax, ax                                 
    5F39  jne L_5F55                                  
    5F3B  push word ptr [bp + 6]                      
    5F3E  mov ax, 6                                   
    5F41  push ax                                     
    5F42  xor ax, ax                                  
    5F44  push ax                                     
    5F45  push ax                                     
    5F46  push word ptr [0x40c8]                      
    5F4A  push word ptr [0x40c6]                      
    5F4E  call sub_1617                               
    5F51  mov sp, bp                                  
    5F53  jmp L_5F9C                                  
L_5F55:
    5F55  mov ax, word ptr [0x40cc]                   
    5F58  mov bx, word ptr [0x40ca]                   
    5F5C  mov cx, 1                                   
    5F5F  mov dx, 0x86a0                              
    5F62  call sub_8E23                               
    5F65  jge L_5F81                                  
    5F67  push word ptr [bp + 6]                      
    5F6A  mov ax, 6                                   
    5F6D  push ax                                     
    5F6E  xor ax, ax                                  
    5F70  push ax                                     
    5F71  mov ax, 0xec                                
    5F74  push ax                                     
    5F75  push word ptr [0x40cc]                      
    5F79  push bx                                     
    5F7A  call sub_1617                               
    5F7D  mov sp, bp                                  
    5F7F  jmp L_5F9C                                  
L_5F81:
    5F81  push word ptr [bp + 6]                      
    5F84  mov ax, 6                                   
    5F87  push ax                                     
    5F88  xor ax, ax                                  
    5F8A  push ax                                     
    5F8B  mov ax, 0xf8                                
    5F8E  push ax                                     
    5F8F  push word ptr [0x40cc]                      
    5F93  push word ptr [0x40ca]                      
    5F97  call sub_1617                               
    5F9A  mov sp, bp                                  
L_5F9C:
    5F9C  add sp, 2                                   
    5F9F  pop bp                                      
    5FA0  ret                                         

;----------------------------------------------------------------------------
sub_5FA1:
    5FA1  push bp                                     
    5FA2  sub sp, 4                                   
    5FA5  mov bp, sp                                  
    5FA7  call sub_8B45                               
    5FAA  test ax, ax                                 
    5FAC  je L_5FB1                                   
    5FAE  jmp L_6042                                  
L_5FB1:
    5FB1  mov ax, word ptr [bp + 8]                   
    5FB4  xor bx, bx                                  
    5FB6  test ax, ax                                 
    5FB8  jns L_5FBB                                  
    5FBA  dec bx                                      
L_5FBB:
    5FBB  mov cx, word ptr [0x40c6]                   
    5FBF  add cx, ax                                  
    5FC1  mov dx, word ptr [0x40c8]                   
    5FC5  adc dx, bx                                  
    5FC7  mov ax, dx                                  
    5FC9  mov bx, cx                                  
    5FCB  mov word ptr [0x40c6], cx                   
    5FCF  mov cx, 0xf                                 
    5FD2  mov word ptr [0x40c8], dx                   
    5FD6  mov dx, 0x423f                              
    5FD9  call sub_8E23                               
    5FDC  jle L_5FEA                                  
    5FDE  mov word ptr [0x40c8], 0                    
    5FE4  mov word ptr [0x40c6], 0                    
L_5FEA:
    5FEA  mov ax, 1                                   
    5FED  push ax                                     
    5FEE  mov ax, 6                                   
    5FF1  push ax                                     
    5FF2  xor ax, ax                                  
    5FF4  push ax                                     
    5FF5  push ax                                     
    5FF6  push word ptr [0x40c8]                      
    5FFA  push word ptr [0x40c6]                      
    5FFE  call sub_1617                               
    6001  mov sp, bp                                  
    6003  mov ax, word ptr [0x40c8]                   
    6006  mov bx, word ptr [0x40c6]                   
    600A  mov cx, word ptr [0x40d0]                   
    600E  mov dx, word ptr [0x40ce]                   
    6012  call sub_8E23                               
    6015  jge L_601A                                  
    6017  jmp L_60FD                                  
L_601A:
    601A  mov ax, 1                                   
    601D  push ax                                     
    601E  call sub_8AF0                               
    6021  mov sp, bp                                  
    6023  cmp ax, 5                                   
    6026  jge L_6034                                  
    6028  mov ax, 1                                   
    602B  push ax                                     
    602C  call sub_8B0C                               
    602F  mov sp, bp                                  
    6031  call sub_6345                               
L_6034:
    6034  add word ptr [0x40ce], 0x3e8                
    603A  adc word ptr [0x40d0], 0                    
    603F  jmp L_60FD                                  
L_6042:
    6042  mov ax, word ptr [bp + 8]                   
    6045  xor bx, bx                                  
    6047  test ax, ax                                 
    6049  jns L_604C                                  
    604B  dec bx                                      
L_604C:
    604C  mov cx, word ptr [0x40ca]                   
    6050  add cx, ax                                  
    6052  mov dx, word ptr [0x40cc]                   
    6056  adc dx, bx                                  
    6058  mov ax, dx                                  
    605A  mov bx, cx                                  
    605C  mov word ptr [0x40ca], cx                   
    6060  mov cx, 0xf                                 
    6063  mov word ptr [0x40cc], dx                   
    6067  mov dx, 0x423f                              
    606A  call sub_8E23                               
    606D  jle L_607B                                  
    606F  mov word ptr [0x40cc], 0                    
    6075  mov word ptr [0x40ca], 0                    
L_607B:
    607B  mov ax, word ptr [0x40cc]                   
    607E  mov bx, word ptr [0x40ca]                   
    6082  mov cx, 1                                   
    6085  mov dx, 0x86a0                              
    6088  call sub_8E23                               
    608B  jge L_60A8                                  
    608D  mov ax, 1                                   
    6090  push ax                                     
    6091  mov ax, 6                                   
    6094  push ax                                     
    6095  xor ax, ax                                  
    6097  push ax                                     
    6098  mov ax, 0xec                                
    609B  push ax                                     
    609C  push word ptr [0x40cc]                      
    60A0  push bx                                     
    60A1  call sub_1617                               
    60A4  mov sp, bp                                  
    60A6  jmp L_60C4                                  
L_60A8:
    60A8  mov ax, 1                                   
    60AB  push ax                                     
    60AC  mov ax, 6                                   
    60AF  push ax                                     
    60B0  xor ax, ax                                  
    60B2  push ax                                     
    60B3  mov ax, 0xf8                                
    60B6  push ax                                     
    60B7  push word ptr [0x40cc]                      
    60BB  push word ptr [0x40ca]                      
    60BF  call sub_1617                               
    60C2  mov sp, bp                                  
L_60C4:
    60C4  mov ax, word ptr [0x40cc]                   
    60C7  mov bx, word ptr [0x40ca]                   
    60CB  mov cx, word ptr [0x40d4]                   
    60CF  mov dx, word ptr [0x40d2]                   
    60D3  call sub_8E23                               
    60D6  jle L_60FD                                  
    60D8  mov ax, 2                                   
    60DB  push ax                                     
    60DC  call sub_8AF0                               
    60DF  mov sp, bp                                  
    60E1  cmp ax, 5                                   
    60E4  jge L_60F2                                  
    60E6  mov ax, 2                                   
    60E9  push ax                                     
    60EA  call sub_8B0C                               
    60ED  mov sp, bp                                  
    60EF  call sub_6345                               
L_60F2:
    60F2  add word ptr [0x40d2], 0x3e8                
    60F8  adc word ptr [0x40d4], 0                    
L_60FD:
    60FD  call sub_8A32                               
    6100  call sub_8A32                               
    6103  call sub_8A32                               
    6106  add sp, 4                                   
    6109  pop bp                                      
    610A  ret                                         

;----------------------------------------------------------------------------
sub_610B:
    610B  push bp                                     
    610C  sub sp, 8                                   
    610F  mov bp, sp                                  
    6111  xor ax, ax                                  
    6113  push ax                                     
    6114  call sub_5FA1                               
    6117  mov sp, bp                                  
    6119  call sub_8B45                               
    611C  test ax, ax                                 
    611E  jne L_6130                                  
    6120  mov ax, word ptr [0x40c8]                   
    6123  mov bx, word ptr [0x40c6]                   
    6127  mov word ptr [0x40c4], ax                   
    612A  mov word ptr [0x40c2], bx                   
    612E  jmp L_613E                                  
L_6130:
    6130  mov ax, word ptr [0x40cc]                   
    6133  mov bx, word ptr [0x40ca]                   
    6137  mov word ptr [0x40c4], ax                   
    613A  mov word ptr [0x40c2], bx                   
L_613E:
    613E  mov ax, word ptr [0x40c4]                   
    6141  mov bx, word ptr [0x40c2]                   
    6145  mov cx, word ptr [0x4132]                   
    6149  mov dx, word ptr [0x4130]                   
    614D  call sub_8E23                               
    6150  jle L_61C2                                  
    6152  xor ax, ax                                  
    6154  push ax                                     
    6155  call sub_04AE                               
    6158  mov sp, bp                                  
    615A  call sub_62D0                               
    615D  mov ax, 0x4166                              ; "PLAYER "
    6160  push ax                                     
    6161  mov ax, 0x4fee                              
    6164  push ax                                     
    6165  call sub_8D2D                               
    6168  mov sp, bp                                  
    616A  call sub_8B45                               
    616D  test ax, ax                                 
    616F  jne L_6180                                  
    6171  mov ax, 0x416e                              
    6174  push ax                                     
    6175  mov ax, 0x4fee                              
    6178  push ax                                     
    6179  call sub_8DF4                               
    617C  mov sp, bp                                  
    617E  jmp L_618D                                  
L_6180:
    6180  mov ax, 0x4170                              
    6183  push ax                                     
    6184  mov ax, 0x4fee                              
    6187  push ax                                     
    6188  call sub_8DF4                               
    618B  mov sp, bp                                  
L_618D:
    618D  mov ax, 2                                   
    6190  push ax                                     
    6191  xor ax, ax                                  
    6193  push ax                                     
    6194  mov ax, 0x6c                                
    6197  push ax                                     
    6198  mov ax, 0x4fee                              
    619B  push ax                                     
    619C  call sub_11A4                               
    619F  mov sp, bp                                  
    61A1  mov ax, 2                                   
    61A4  push ax                                     
    61A5  mov ax, 0x28                                
    61A8  push ax                                     
    61A9  mov ax, 0x40                                
    61AC  push ax                                     
    61AD  mov ax, 0x4172                              ; " NEW HIGH SCORE "
    61B0  push ax                                     
    61B1  call sub_11A4                               
    61B4  mov sp, bp                                  
    61B6  call sub_65B5                               
    61B9  call sub_6807                               
    61BC  call sub_6521                               
    61BF  jmp L_62CB                                  
L_61C2:
    61C2  call sub_8A3B                               
    61C5  mov ax, 3                                   
    61C8  push ax                                     
    61C9  xor ax, ax                                  
    61CB  push ax                                     
    61CC  mov ax, 0x68                                
    61CF  push ax                                     
    61D0  mov ax, 0x4183                              ; "GAME OVER"
    61D3  push ax                                     
    61D4  call sub_11A4                               
    61D7  mov sp, bp                                  
    61D9  call sub_7E7C                               
    61DC  mov ax, 0x28                                
    61DF  push ax                                     
    61E0  call sub_7FD5                               
    61E3  mov sp, bp                                  
    61E5  call sub_7F36                               
    61E8  mov word ptr [bp + 4], 0                    
    61ED  nop                                         
    61EE  nop                                         
    61EF  nop                                         
    61F0  nop                                         
    61F1  nop                                         
    61F2  nop                                         
    61F3  jmp L_62AB                                  
    61F6  db C7, 46, 02, 00, 00, 83, 7E, 02, 08, 7D, 4D, B8, 01, 00, 50, E8
    6206  db 38, A3, 8B, E5, B8, 01, 00, 50, E8, D6, A2, 8B, E5, B8, 01, 00
    6216  db 50, E8, 31, A3, 8B, E5, 33, C0, 50, E8, 1E, A3, 8B, E5, C7, 46
    6226  db 06, 00, 00, 8B, 46, 06, 3D, 6F, 00, 7D, 08, 89, 46, 06, FF, 46
    6236  db 06, EB, F0, 33, C0, 50, E8, A8, A2, 8B, E5, 33, C0, 50, E8, 04
    6246  db A3, 8B, E5, FF, 46, 02, EB, AD, C7, 46, 02, 00, 00, 83, 7E, 02
    6256  db 08, 7D, 4C, B8, 01, 00, 50, E8, E0, A2, 8B, E5, B8, 01, 00, 50
    6266  db E8, E2, A2, 8B, E5, 33, C0, 50, E8, 76, A2, 8B, E5, 33, C0, 50
    6276  db E8, C7, A2, 8B, E5, C7, 46, 06, 00, 00, 8B, 46, 06, 3D, 6F, 00
    6286  db 7D, 08, 89, 46, 06, FF, 46, 06, EB, F0, 33, C0, 50, E8, 51, A2
    6296  db 8B, E5, 33, C0, 50, E8, AD, A2, 8B, E5, FF, 46, 02, EB, AE, FF
    62A6  db 46, 04, E9, 42, FF
L_62AB:
    62AB  call sub_7EFF                               
    62AE  mov ax, 3                                   
    62B1  push ax                                     
    62B2  xor ax, ax                                  
    62B4  push ax                                     
    62B5  mov ax, 0x68                                
    62B8  push ax                                     
    62B9  mov ax, 0x418d                              ; "         "
    62BC  push ax                                     
    62BD  call sub_11A4                               
    62C0  mov sp, bp                                  
    62C2  mov ax, 1                                   
    62C5  push ax                                     
    62C6  call sub_0540                               
    62C9  mov sp, bp                                  
L_62CB:
    62CB  add sp, 8                                   
    62CE  pop bp                                      
    62CF  ret                                         

;----------------------------------------------------------------------------
sub_62D0:
    62D0  push bp                                     
    62D1  sub sp, 2                                   
    62D4  mov bp, sp                                  
    62D6  mov ax, 3                                   
    62D9  push ax                                     
    62DA  mov ax, 6                                   
    62DD  push ax                                     
    62DE  xor ax, ax                                  
    62E0  push ax                                     
    62E1  push ax                                     
    62E2  push word ptr [0x40c8]                      
    62E6  push word ptr [0x40c6]                      
    62EA  call sub_1617                               
    62ED  mov sp, bp                                  
    62EF  call sub_8B4D                               
    62F2  cmp ax, 2                                   
    62F5  jne L_6340                                  
    62F7  mov ax, word ptr [0x40cc]                   
    62FA  mov bx, word ptr [0x40ca]                   
    62FE  mov cx, 1                                   
    6301  mov dx, 0x86a0                              
    6304  call sub_8E23                               
    6307  jge L_6324                                  
    6309  mov ax, 3                                   
    630C  push ax                                     
    630D  mov ax, 6                                   
    6310  push ax                                     
    6311  xor ax, ax                                  
    6313  push ax                                     
    6314  mov ax, 0xec                                
    6317  push ax                                     
    6318  push word ptr [0x40cc]                      
    631C  push bx                                     
    631D  call sub_1617                               
    6320  mov sp, bp                                  
    6322  jmp L_6340                                  
L_6324:
    6324  mov ax, 3                                   
    6327  push ax                                     
    6328  mov ax, 6                                   
    632B  push ax                                     
    632C  xor ax, ax                                  
    632E  push ax                                     
    632F  mov ax, 0xf8                                
    6332  push ax                                     
    6333  push word ptr [0x40cc]                      
    6337  push word ptr [0x40ca]                      
    633B  call sub_1617                               
    633E  mov sp, bp                                  
L_6340:
    6340  add sp, 2                                   
    6343  pop bp                                      
    6344  ret                                         

;----------------------------------------------------------------------------
sub_6345:
    6345  push bp                                     
    6346  sub sp, 6                                   
    6349  mov bp, sp                                  
    634B  mov ax, 1                                   
    634E  push ax                                     
    634F  call sub_8AF0                               
    6352  mov sp, bp                                  
    6354  dec ax                                      
    6355  mov word ptr [bp + 2], 1                    
    635A  mov word ptr [bp + 4], ax                   
L_635D:
    635D  mov ax, word ptr [bp + 2]                   
    6360  cmp ax, 5                                   
    6363  jge L_639F                                  
    6365  cmp word ptr [bp + 4], 0                    
    6369  jle L_637F                                  
    636B  mov bx, 0x14                                
    636E  imul bx                                     
    6370  add ax, 0x3c                                
    6373  xor bx, bx                                  
    6375  push bx                                     
    6376  push ax                                     
    6377  push bx                                     
    6378  call sub_201A                               
    637B  mov sp, bp                                  
    637D  jmp L_6397                                  
L_637F:
    637F  mov ax, word ptr [bp + 2]                   
    6382  mov bx, 0x14                                
    6385  imul bx                                     
    6387  add ax, 0x3c                                
    638A  xor bx, bx                                  
    638C  push bx                                     
    638D  push ax                                     
    638E  mov ax, 2                                   
    6391  push ax                                     
    6392  call sub_201A                               
    6395  mov sp, bp                                  
L_6397:
    6397  dec word ptr [bp + 4]                       
    639A  inc word ptr [bp + 2]                       
    639D  jmp L_635D                                  
L_639F:
    639F  call sub_8B4D                               
    63A2  cmp ax, 2                                   
    63A5  jne L_6402                                  
    63A7  mov ax, 2                                   
    63AA  push ax                                     
    63AB  call sub_8AF0                               
    63AE  mov sp, bp                                  
    63B0  dec ax                                      
    63B1  mov word ptr [bp + 2], 1                    
    63B6  mov word ptr [bp + 4], ax                   
L_63B9:
    63B9  mov ax, word ptr [bp + 2]                   
    63BC  cmp ax, 5                                   
    63BF  jge L_6402                                  
    63C1  cmp word ptr [bp + 4], 0                    
    63C5  jle L_63E0                                  
    63C7  mov bx, 0x14                                
    63CA  imul bx                                     
    63CC  mov bx, 0xf4                                
    63CF  sub bx, ax                                  
    63D1  xor ax, ax                                  
    63D3  push ax                                     
    63D4  push bx                                     
    63D5  mov ax, 1                                   
    63D8  push ax                                     
    63D9  call sub_201A                               
    63DC  mov sp, bp                                  
    63DE  jmp L_63FA                                  
L_63E0:
    63E0  mov ax, word ptr [bp + 2]                   
    63E3  mov bx, 0x14                                
    63E6  imul bx                                     
    63E8  mov bx, 0xf4                                
    63EB  sub bx, ax                                  
    63ED  xor ax, ax                                  
    63EF  push ax                                     
    63F0  push bx                                     
    63F1  mov ax, 2                                   
    63F4  push ax                                     
    63F5  call sub_201A                               
    63F8  mov sp, bp                                  
L_63FA:
    63FA  dec word ptr [bp + 4]                       
    63FD  inc word ptr [bp + 2]                       
    6400  jmp L_63B9                                  
L_6402:
    6402  add sp, 6                                   
    6405  pop bp                                      
    6406  ret                                         

;----------------------------------------------------------------------------
sub_6407:
    6407  push bp                                     
    6408  sub sp, 2                                   
    640B  mov bp, sp                                  
    640D  call sub_8B4D                               
    6410  dec ax                                      
    6411  jne L_643F                                  
    6413  mov ax, 3                                   
    6416  push ax                                     
    6417  mov ax, 0x19                                
    641A  push ax                                     
    641B  mov ax, 0xdc                                
    641E  push ax                                     
    641F  mov ax, 0x4197                              ; "ONE"
    6422  push ax                                     
    6423  call sub_11A4                               
    6426  mov sp, bp                                  
    6428  mov ax, 3                                   
    642B  push ax                                     
    642C  mov ax, 0x27                                
    642F  push ax                                     
    6430  mov ax, 0xc0                                
    6433  push ax                                     
    6434  mov ax, 0x419b                              ; " PLAYER "
    6437  push ax                                     
    6438  call sub_11A4                               
    643B  mov sp, bp                                  
    643D  jmp L_6469                                  
L_643F:
    643F  mov ax, 3                                   
    6442  push ax                                     
    6443  mov ax, 0x19                                
    6446  push ax                                     
    6447  mov ax, 0xdc                                
    644A  push ax                                     
    644B  mov ax, 0x41a4                              ; "TWO"
    644E  push ax                                     
    644F  call sub_11A4                               
    6452  mov sp, bp                                  
    6454  mov ax, 3                                   
    6457  push ax                                     
    6458  mov ax, 0x27                                
    645B  push ax                                     
    645C  mov ax, 0xb8                                
    645F  push ax                                     
    6460  mov ax, 0x41a8                              ; " PLAYERS"
    6463  push ax                                     
    6464  call sub_11A4                               
    6467  mov sp, bp                                  
L_6469:
    6469  add sp, 2                                   
    646C  pop bp                                      
    646D  ret                                         

;----------------------------------------------------------------------------
sub_646E:
    646E  push bp                                     
    646F  sub sp, 6                                   
    6472  mov bp, sp                                  
    6474  mov ax, 3                                   
    6477  push ax                                     
    6478  mov ax, 0x19                                
    647B  push ax                                     
    647C  mov ax, 0x10                                
    647F  push ax                                     
    6480  mov ax, 0x41b1                              ; "HIGH SCORES"
    6483  push ax                                     
    6484  call sub_11A4                               
    6487  mov sp, bp                                  
    6489  mov word ptr [bp + 4], 2                    
    648E  mov word ptr [bp + 2], 1                    
L_6493:
    6493  cmp word ptr [bp + 2], 0xb                  
    6497  jl L_649C                                   
    6499  jmp L_651C                                  
L_649C:
    649C  mov ax, 0x41bd                              
    649F  push ax                                     
    64A0  mov ax, 0x40e0                              
    64A3  push ax                                     
    64A4  call sub_8D2D                               
    64A7  mov sp, bp                                  
    64A9  mov ax, word ptr [bp + 2]                   
    64AC  shl ax, 1                                   
    64AE  shl ax, 1                                   
    64B0  add ax, 0x4134                              
    64B3  push ax                                     
    64B4  mov ax, 0x40e0                              
    64B7  push ax                                     
    64B8  call sub_8DF4                               
    64BB  mov sp, bp                                  
    64BD  mov ax, 0x41be                              ; "  "
    64C0  push ax                                     
    64C1  mov ax, 0x40e0                              
    64C4  push ax                                     
    64C5  call sub_8DF4                               
    64C8  mov sp, bp                                  
    64CA  mov ax, word ptr [bp + 2]                   
    64CD  shl ax, 1                                   
    64CF  shl ax, 1                                   
    64D1  mov si, ax                                  
    64D3  mov ax, 1                                   
    64D6  push ax                                     
    64D7  push word ptr [si + 0x410a]                 
    64DB  push word ptr [si + 0x4108]                 
    64DF  mov ax, 0x40d6                              
    64E2  push ax                                     
    64E3  call sub_68E5                               
    64E6  mov sp, bp                                  
    64E8  mov ax, 0x40d6                              
    64EB  push ax                                     
    64EC  mov ax, 0x40e0                              
    64EF  push ax                                     
    64F0  call sub_8DF4                               
    64F3  mov sp, bp                                  
    64F5  mov ax, word ptr [bp + 2]                   
    64F8  mov bx, 0xd                                 
    64FB  imul bx                                     
    64FD  add ax, 0x1f                                
    6500  push word ptr [bp + 4]                      
    6503  push ax                                     
    6504  mov ax, 0x10                                
    6507  push ax                                     
    6508  mov ax, 0x40e0                              
    650B  push ax                                     
    650C  call sub_11A4                               
    650F  mov sp, bp                                  
    6511  mov word ptr [bp + 4], 1                    
    6516  inc word ptr [bp + 2]                       
    6519  jmp L_6493                                  
L_651C:
    651C  add sp, 6                                   
    651F  pop bp                                      
    6520  ret                                         

;----------------------------------------------------------------------------
sub_6521:
    6521  push bp                                     
    6522  sub sp, 6                                   
    6525  mov bp, sp                                  
    6527  mov ax, 0x41c1                              
    652A  push ax                                     
    652B  mov ax, 0x46                                
    652E  push ax                                     
    652F  call sub_8D2D                               
    6532  mov sp, bp                                  
    6534  mov word ptr [bp + 2], 1                    
L_6539:
    6539  cmp word ptr [bp + 2], 0xb                  
    653D  jge L_65AA                                  
    653F  mov ax, 0x41bd                              
    6542  push ax                                     
    6543  mov ax, 0x40e0                              
    6546  push ax                                     
    6547  call sub_8D2D                               
    654A  mov sp, bp                                  
    654C  mov ax, word ptr [bp + 2]                   
    654F  shl ax, 1                                   
    6551  shl ax, 1                                   
    6553  add ax, 0x4134                              
    6556  push ax                                     
    6557  mov ax, 0x40e0                              
    655A  push ax                                     
    655B  call sub_8DF4                               
    655E  mov sp, bp                                  
    6560  mov ax, 0x41be                              ; "  "
    6563  push ax                                     
    6564  mov ax, 0x40e0                              
    6567  push ax                                     
    6568  call sub_8DF4                               
    656B  mov sp, bp                                  
    656D  mov ax, word ptr [bp + 2]                   
    6570  shl ax, 1                                   
    6572  shl ax, 1                                   
    6574  mov si, ax                                  
    6576  mov ax, 1                                   
    6579  push ax                                     
    657A  push word ptr [si + 0x410a]                 
    657E  push word ptr [si + 0x4108]                 
    6582  mov ax, 0x40d6                              
    6585  push ax                                     
    6586  call sub_68E5                               
    6589  mov sp, bp                                  
    658B  mov ax, 0x40d6                              
    658E  push ax                                     
    658F  mov ax, 0x40e0                              
    6592  push ax                                     
    6593  call sub_8DF4                               
    6596  mov sp, bp                                  
    6598  mov ax, 0x40e0                              
    659B  push ax                                     
    659C  mov ax, 0x46                                
    659F  push ax                                     
    65A0  call sub_8DF4                               
    65A3  mov sp, bp                                  
    65A5  inc word ptr [bp + 2]                       
    65A8  jmp L_6539                                  
L_65AA:
    65AA  call sub_02B8                               
    65AD  call sub_5EB1                               
    65B0  add sp, 6                                   
    65B3  pop bp                                      
    65B4  ret                                         

;----------------------------------------------------------------------------
sub_65B5:
    65B5  push bp                                     
    65B6  sub sp, 0xe                                 
    65B9  mov bp, sp                                  
    65BB  mov ax, 3                                   
    65BE  push ax                                     
    65BF  mov ax, 0x46                                
    65C2  push ax                                     
    65C3  mov ax, 0x64                                
    65C6  push ax                                     
    65C7  mov ax, 0x41c3                              ; "ENTER YOUR"
    65CA  push ax                                     
    65CB  call sub_11A4                               
    65CE  mov sp, bp                                  
    65D0  mov ax, 3                                   
    65D3  push ax                                     
    65D4  mov ax, 0x5a                                
    65D7  push ax                                     
    65D8  mov ax, 0x64                                
    65DB  push ax                                     
    65DC  mov ax, 0x41ce                              ; " INITIALS"
    65DF  push ax                                     
    65E0  call sub_11A4                               
    65E3  mov sp, bp                                  
    65E5  mov ax, 3                                   
    65E8  push ax                                     
    65E9  mov ax, 0x82                                
    65EC  push ax                                     
    65ED  mov ax, 0x80                                
    65F0  push ax                                     
    65F1  mov ax, 0x41d8                              ; "_ _ _"
    65F4  push ax                                     
    65F5  call sub_11A4                               
    65F8  mov sp, bp                                  
    65FA  mov ax, 0x4162                              ; "..."
    65FD  push ax                                     
    65FE  mov ax, 0x4134                              ; "..."
    6601  push ax                                     
    6602  call sub_8D2D                               
    6605  mov sp, bp                                  
    6607  call sub_7E7C                               
    660A  mov ax, 0x28                                
    660D  push ax                                     
    660E  call sub_7FD5                               
    6611  mov sp, bp                                  
    6613  call sub_7F36                               
    6616  xor ax, ax                                  
    6618  mov word ptr [bp + 8], ax                   
    661B  mov word ptr [0x4160], ax                   
L_661E:
    661E  cmp word ptr [bp + 8], 3                    
    6622  jge L_669A                                  
    6624  mov word ptr [bp + 6], 0                    
L_6629:
    6629  cmp word ptr [bp + 6], 0                    
    662D  jne L_6669                                  
    662F  cmp word ptr [0x4160], 0                    
    6634  jne L_6669                                  
    6636  mov ax, word ptr [bp + 8]                   
    6639  mov bx, 0x18                                
    663C  imul bx                                     
    663E  add ax, 0x80                                
    6641  mov bx, 0x82                                
    6644  push bx                                     
    6645  push ax                                     
    6646  call sub_674D                               
    6649  mov sp, bp                                  
    664B  mov word ptr [bp + 6], ax                   
    664E  cmp word ptr [bp + 8], 0                    
    6652  je L_665C                                   
    6654  cmp ax, 0xe                                 
    6657  jne L_665C                                  
    6659  dec word ptr [bp + 8]                       
L_665C:
    665C  push word ptr [bp + 6]                      
    665F  call sub_8155                               
    6662  mov sp, bp                                  
    6664  mov word ptr [bp + 6], ax                   
    6667  jmp L_6629                                  
L_6669:
    6669  cmp word ptr [bp + 6], 0                    
    666D  je L_6695                                   
    666F  mov ax, word ptr [bp + 8]                   
    6672  mov bx, 0x18                                
    6675  imul bx                                     
    6677  add ax, 0x80                                
    667A  mov bx, 3                                   
    667D  push bx                                     
    667E  mov bx, 0x82                                
    6681  push bx                                     
    6682  push ax                                     
    6683  push word ptr [bp + 6]                      
    6686  call sub_11E4                               
    6689  mov sp, bp                                  
    668B  mov ax, word ptr [bp + 6]                   
    668E  mov si, word ptr [bp + 8]                   
    6691  mov byte ptr [si + 0x4134], al              
L_6695:
    6695  inc word ptr [bp + 8]                       
    6698  jmp L_661E                                  
L_669A:
    669A  mov byte ptr [0x658], 0                     
    669F  mov word ptr [bp + 6], 0                    
L_66A4:
    66A4  cmp word ptr [bp + 6], 0x14                 
    66A8  jge L_66B8                                  
    66AA  mov ax, 0xf                                 
    66AD  push ax                                     
    66AE  call sub_66E1                               
    66B1  mov sp, bp                                  
    66B3  inc word ptr [bp + 6]                       
    66B6  jmp L_66A4                                  
L_66B8:
    66B8  call sub_7EFF                               
    66BB  xor ax, ax                                  
    66BD  push ax                                     
    66BE  call sub_04AE                               
    66C1  mov sp, bp                                  
    66C3  xor ax, ax                                  
    66C5  push ax                                     
    66C6  call sub_04E7                               
    66C9  mov sp, bp                                  
    66CB  xor ax, ax                                  
    66CD  push ax                                     
    66CE  call sub_054B                               
    66D1  mov sp, bp                                  
    66D3  mov ax, 1                                   
    66D6  push ax                                     
    66D7  call sub_0540                               
    66DA  mov sp, bp                                  
    66DC  add sp, 0xe                                 
    66DF  pop bp                                      
    66E0  ret                                         

;----------------------------------------------------------------------------
sub_66E1:
    66E1  push bp                                     
    66E2  sub sp, 9                                   
    66E5  mov bp, sp                                  
    66E7  mov byte ptr [bp + 8], 0x13                 
    66EB  xor ax, ax                                  
    66ED  push ax                                     
    66EE  call sub_0540                               
    66F1  mov sp, bp                                  
    66F3  mov word ptr [bp + 2], 0                    
L_66F8:
    66F8  mov ax, word ptr [bp + 2]                   
    66FB  cmp ax, word ptr [bp + 0xd]                 
    66FE  jge L_6748                                  
    6700  mov ax, 1                                   
    6703  push ax                                     
    6704  call sub_04E7                               
    6707  mov sp, bp                                  
    6709  mov word ptr [bp + 6], 0                    
L_670E:
    670E  mov al, byte ptr [bp + 8]                   
    6711  xor ah, ah                                  
    6713  mov bx, word ptr [bp + 6]                   
    6716  cmp bx, ax                                  
    6718  jge L_6722                                  
    671A  mov word ptr [bp + 6], bx                   
    671D  inc word ptr [bp + 6]                       
    6720  jmp L_670E                                  
L_6722:
    6722  xor ax, ax                                  
    6724  push ax                                     
    6725  call sub_04E7                               
    6728  mov sp, bp                                  
    672A  mov word ptr [bp + 6], 0                    
L_672F:
    672F  mov al, byte ptr [bp + 8]                   
    6732  xor ah, ah                                  
    6734  mov bx, word ptr [bp + 6]                   
    6737  cmp bx, ax                                  
    6739  jge L_6743                                  
    673B  mov word ptr [bp + 6], bx                   
    673E  inc word ptr [bp + 6]                       
    6741  jmp L_672F                                  
L_6743:
    6743  inc word ptr [bp + 2]                       
    6746  jmp L_66F8                                  
L_6748:
    6748  add sp, 9                                   
    674B  pop bp                                      
    674C  ret                                         

;----------------------------------------------------------------------------
sub_674D:
    674D  push bp                                     
    674E  sub sp, 6                                   
    6751  mov bp, sp                                  
    6753  mov byte ptr [0x658], 0                     
    6758  mov ax, 3                                   
    675B  push ax                                     
    675C  push word ptr [bp + 0xc]                    
    675F  push word ptr [bp + 0xa]                    
    6762  mov ax, 0x5f                                
    6765  push ax                                     
    6766  call sub_11E4                               
    6769  mov sp, bp                                  
    676B  mov word ptr [bp + 4], 0                    
L_6770:
    6770  cmp word ptr [bp + 4], 0x32                 
    6774  jl L_6779                                   
    6776  jmp L_67FA                                  
L_6779:
    6779  mov word ptr [bp + 2], 0                    
L_677E:
    677E  cmp word ptr [bp + 2], 0x28                 
    6782  jge L_67AD                                  
    6784  mov al, byte ptr [0x658]                    
    6787  xor ah, ah                                  
    6789  and ax, 0x80                                
    678C  jne L_679F                                  
    678E  cmp byte ptr [0x658], 0                     
    6793  je L_679F                                   
    6795  mov al, byte ptr [0x658]                    
    6798  xor ah, ah                                  
    679A  add sp, 6                                   
    679D  pop bp                                      
    679E  ret                                         
L_679F:
    679F  mov ax, 0xf                                 
    67A2  push ax                                     
    67A3  call sub_66E1                               
    67A6  mov sp, bp                                  
    67A8  inc word ptr [bp + 2]                       
    67AB  jmp L_677E                                  
L_67AD:
    67AD  mov word ptr [bp + 2], 0                    
L_67B2:
    67B2  cmp word ptr [bp + 2], 0x28                 
    67B6  jge L_67F4                                  
    67B8  mov al, byte ptr [0x658]                    
    67BB  xor ah, ah                                  
    67BD  and ax, 0x80                                
    67C0  jne L_67E6                                  
    67C2  cmp byte ptr [0x658], 0                     
    67C7  je L_67E6                                   
    67C9  mov ax, 3                                   
    67CC  push ax                                     
    67CD  push word ptr [bp + 0xc]                    
    67D0  push word ptr [bp + 0xa]                    
    67D3  mov ax, 0x5f                                
    67D6  push ax                                     
    67D7  call sub_11E4                               
    67DA  mov sp, bp                                  
    67DC  mov al, byte ptr [0x658]                    
    67DF  xor ah, ah                                  
    67E1  add sp, 6                                   
    67E4  pop bp                                      
    67E5  ret                                         
L_67E6:
    67E6  mov ax, 0xf                                 
    67E9  push ax                                     
    67EA  call sub_66E1                               
    67ED  mov sp, bp                                  
    67EF  inc word ptr [bp + 2]                       
    67F2  jmp L_67B2                                  
L_67F4:
    67F4  inc word ptr [bp + 4]                       
    67F7  jmp L_6770                                  
L_67FA:
    67FA  mov word ptr [0x4160], 1                    
    6800  xor ax, ax                                  
    6802  add sp, 6                                   
    6805  pop bp                                      
    6806  ret                                         

;----------------------------------------------------------------------------
sub_6807:
    6807  push bp                                     
    6808  sub sp, 0xa                                 
    680B  mov bp, sp                                  
    680D  mov word ptr [bp + 8], 0xa                  
L_6812:
    6812  mov ax, word ptr [bp + 8]                   
    6815  cmp ax, 1                                   
    6818  jle L_6839                                  
    681A  shl ax, 1                                   
    681C  shl ax, 1                                   
    681E  mov si, ax                                  
    6820  mov ax, word ptr [0x40c4]                   
    6823  mov bx, word ptr [0x40c2]                   
    6827  mov cx, word ptr [si + 0x4106]              
    682B  mov dx, word ptr [si + 0x4104]              
    682F  call sub_8E23                               
    6832  jl L_6839                                   
    6834  dec word ptr [bp + 8]                       
    6837  jmp L_6812                                  
L_6839:
    6839  mov word ptr [bp + 6], 0xa                  
L_683E:
    683E  mov ax, word ptr [bp + 6]                   
    6841  cmp ax, word ptr [bp + 8]                   
    6844  jle L_6874                                  
    6846  shl ax, 1                                   
    6848  shl ax, 1                                   
    684A  mov si, ax                                  
    684C  mov bx, word ptr [si + 0x4106]              
    6850  mov cx, word ptr [si + 0x4104]              
    6854  mov word ptr [si + 0x410a], bx              
    6858  mov word ptr [si + 0x4108], cx              
    685C  mov word ptr [bp], ax                       
    685F  add ax, 0x4134                              
    6862  mov bx, si                                  
    6864  add bx, 0x4130                              
    6868  push bx                                     
    6869  push ax                                     
    686A  call sub_8D2D                               
    686D  mov sp, bp                                  
    686F  dec word ptr [bp + 6]                       
    6872  jmp L_683E                                  
L_6874:
    6874  mov ax, word ptr [bp + 8]                   
    6877  shl ax, 1                                   
    6879  shl ax, 1                                   
    687B  mov si, ax                                  
    687D  mov bx, word ptr [0x40c4]                   
    6881  mov cx, word ptr [0x40c2]                   
    6885  mov word ptr [si + 0x410a], bx              
    6889  mov word ptr [si + 0x4108], cx              
    688D  add ax, 0x4134                              
    6890  mov bx, 0x4134                              ; "..."
    6893  push bx                                     
    6894  push ax                                     
    6895  call sub_8D2D                               
    6898  mov sp, bp                                  
    689A  add sp, 0xa                                 
    689D  pop bp                                      
    689E  ret                                         

;----------------------------------------------------------------------------
sub_689F:
    689F  push bp                                     
    68A0  mov bp, sp                                  
    68A2  mov ax, 0xfa                                
    68A5  push ax                                     
    68A6  call sub_5FA1                               
    68A9  mov sp, bp                                  
    68AB  pop bp                                      
    68AC  ret                                         

;----------------------------------------------------------------------------
sub_68AD:
    68AD  push bp                                     
    68AE  mov bp, sp                                  
    68B0  mov ax, 0x19                                
    68B3  push ax                                     
    68B4  call sub_5FA1                               
    68B7  mov sp, bp                                  
    68B9  pop bp                                      
    68BA  ret                                         

;----------------------------------------------------------------------------
sub_68BB:
    68BB  push bp                                     
    68BC  mov bp, sp                                  
    68BE  mov ax, 0xfa                                
    68C1  push ax                                     
    68C2  call sub_5FA1                               
    68C5  mov sp, bp                                  
    68C7  pop bp                                      
    68C8  ret                                         

;----------------------------------------------------------------------------
sub_68C9:
    68C9  push bp                                     
    68CA  mov bp, sp                                  
    68CC  mov ax, 0x1f4                               
    68CF  push ax                                     
    68D0  call sub_5FA1                               
    68D3  mov sp, bp                                  
    68D5  pop bp                                      
    68D6  ret                                         

;----------------------------------------------------------------------------
sub_68D7:
    68D7  push bp                                     
    68D8  mov bp, sp                                  
    68DA  mov ax, 0x3e8                               
    68DD  push ax                                     
    68DE  call sub_5FA1                               
    68E1  mov sp, bp                                  
    68E3  pop bp                                      
    68E4  ret                                         

;----------------------------------------------------------------------------
sub_68E5:
    68E5  push bp                                     
    68E6  sub sp, 0x1c                                
    68E9  mov bp, sp                                  
    68EB  xor ax, ax                                  
    68ED  mov word ptr [bp + 0xc], 1                  
    68F2  mov word ptr [bp + 0xa], 0x86a0             
    68F7  mov bx, 0x41bd                              
    68FA  push bx                                     
    68FB  push word ptr [bp + 0x20]                   
    68FE  mov word ptr [bp + 8], ax                   
    6901  mov word ptr [bp + 6], ax                   
    6904  call sub_8D2D                               
    6907  mov sp, bp                                  
L_6909:
    6909  mov ax, word ptr [bp + 0xc]                 
    690C  mov bx, word ptr [bp + 0xa]                 
    690F  xor cx, cx                                  
    6911  mov dx, 1                                   
    6914  call sub_8E23                               
    6917  jg L_691C                                   
    6919  jmp L_699E                                  
L_691C:
    691C  mov ax, word ptr [bp + 0x24]                
    691F  mov bx, word ptr [bp + 0x22]                
    6922  mov cx, word ptr [bp + 0xc]                 
    6925  mov dx, word ptr [bp + 0xa]                 
    6928  call sub_8C7D                               
    692B  mov ax, word ptr [bp + 0x24]                
    692E  mov word ptr [bp + 4], bx                   
    6931  mov bx, word ptr [bp + 0x22]                
    6934  mov cx, word ptr [bp + 0xc]                 
    6937  mov dx, word ptr [bp + 0xa]                 
    693A  call sub_8C7D                               
    693D  mov ax, 0xa                                 
    6940  push ax                                     
    6941  push word ptr [bp + 4]                      
    6944  lea ax, [bp + 0x12]                         
    6947  push ax                                     
    6948  mov word ptr [bp + 0x24], cx                
    694B  mov word ptr [bp + 0x22], dx                
    694E  call sub_8D4C                               
    6951  mov sp, bp                                  
    6953  cmp word ptr [bp + 4], 0                    
    6957  jne L_695F                                  
    6959  cmp word ptr [bp + 8], 0                    
    695D  je L_6972                                   
L_695F:
    695F  lea ax, [bp + 0x12]                         
    6962  push ax                                     
    6963  push word ptr [bp + 0x20]                   
    6966  call sub_8DF4                               
    6969  mov sp, bp                                  
    696B  mov word ptr [bp + 8], 1                    
    6970  jmp L_6984                                  
L_6972:
    6972  cmp word ptr [bp + 0x26], 0                 
    6976  je L_6984                                   
    6978  mov ax, 0x41de                              
    697B  push ax                                     
    697C  push word ptr [bp + 0x20]                   
    697F  call sub_8DF4                               
    6982  mov sp, bp                                  
L_6984:
    6984  mov ax, word ptr [bp + 0xc]                 
    6987  mov bx, word ptr [bp + 0xa]                 
    698A  xor cx, cx                                  
    698C  mov dx, 0xa                                 
    698F  call sub_8C7D                               
    6992  inc word ptr [bp + 6]                       
    6995  mov word ptr [bp + 0xc], ax                 
    6998  mov word ptr [bp + 0xa], bx                 
    699B  jmp L_6909                                  
L_699E:
    699E  mov ax, word ptr [bp + 0x22]                
    69A1  mov bx, 0xa                                 
    69A4  push bx                                     
    69A5  push ax                                     
    69A6  lea bx, [bp + 0x12]                         
    69A9  push bx                                     
    69AA  mov word ptr [bp + 4], ax                   
    69AD  call sub_8D4C                               
    69B0  mov sp, bp                                  
    69B2  lea ax, [bp + 0x12]                         
    69B5  push ax                                     
    69B6  push word ptr [bp + 0x20]                   
    69B9  call sub_8DF4                               
    69BC  mov sp, bp                                  
    69BE  add sp, 0x1c                                
    69C1  pop bp                                      
    69C2  ret                                         

;----------------------------------------------------------------------------
sub_69C3:
    69C3  push bp                                     
    69C4  sub sp, 0xe                                 
    69C7  mov bp, sp                                  
    69C9  mov word ptr [bp + 6], 0                    
    69CE  mov word ptr [bp + 0xc], 1                  
    69D3  mov word ptr [bp + 0xa], 0x86a0             
    69D8  mov si, word ptr [bp + 0x14]                
    69DB  mov word ptr [si + 2], 0                    
    69E0  mov word ptr [si], 0                        
L_69E4:
    69E4  mov ax, word ptr [bp + 0xc]                 
    69E7  mov bx, word ptr [bp + 0xa]                 
    69EA  xor cx, cx                                  
    69EC  xor dx, dx                                  
    69EE  call sub_8E23                               
    69F1  jle L_6A43                                  
    69F3  mov bx, word ptr [bp + 0x12]                
    69F6  add bx, word ptr [bp + 6]                   
    69F9  mov al, byte ptr [bx]                       
    69FB  xor ah, ah                                  
    69FD  push ax                                     
    69FE  call sub_80F5                               
    6A01  mov sp, bp                                  
    6A03  xor bx, bx                                  
    6A05  test ax, ax                                 
    6A07  jns L_6A0A                                  
    6A09  dec bx                                      
L_6A0A:
    6A0A  mov word ptr [bp], ax                       
    6A0D  mov word ptr [bp + 4], ax                   
    6A10  mov ax, word ptr [bp + 0xc]                 
    6A13  mov word ptr [bp + 2], bx                   
    6A16  mov bx, word ptr [bp + 0xa]                 
    6A19  mov cx, word ptr [bp + 2]                   
    6A1C  mov dx, word ptr [bp]                       
    6A1F  call sub_8BFC                               
    6A22  mov si, word ptr [bp + 0x14]                
    6A25  add word ptr [si], bx                       
    6A27  adc word ptr [si + 2], ax                   
    6A2A  mov ax, word ptr [bp + 0xc]                 
    6A2D  mov bx, word ptr [bp + 0xa]                 
    6A30  xor cx, cx                                  
    6A32  mov dx, 0xa                                 
    6A35  call sub_8C7D                               
    6A38  inc word ptr [bp + 6]                       
    6A3B  mov word ptr [bp + 0xc], ax                 
    6A3E  mov word ptr [bp + 0xa], bx                 
    6A41  jmp L_69E4                                  
L_6A43:
    6A43  add sp, 0xe                                 
    6A46  pop bp                                      
    6A47  ret                                         

;----------------------------------------------------------------------------
sub_6A48:
    6A48  push bp                                     
    6A49  sub sp, 0x10                                
    6A4C  mov bp, sp                                  
    6A4E  mov word ptr [bp + 0xc], 0                  
L_6A53:
    6A53  cmp word ptr [bp + 0xc], 0xf                
    6A57  jl L_6A5C                                   
    6A59  jmp L_6B2C                                  
L_6A5C:
    6A5C  mov word ptr [bp + 0xe], 0                  
L_6A61:
    6A61  mov ax, word ptr [bp + 0xe]                 
    6A64  cmp ax, 0xa                                 
    6A67  jl L_6A6C                                   
    6A69  jmp L_6B26                                  
L_6A6C:
    6A6C  mov bx, 0x1e                                
    6A6F  imul bx                                     
    6A71  mov bx, ax                                  
    6A73  mov ax, word ptr [bp + 0xc]                 
    6A76  shl ax, 1                                   
    6A78  add bx, ax                                  
    6A7A  mov word ptr [bx + 0x4438], 0xffff          
    6A80  call sub_8A65                               
    6A83  push ax                                     
    6A84  push word ptr [bp + 0xe]                    
    6A87  push word ptr [bp + 0xc]                    
    6A8A  call sub_8001                               
    6A8D  mov sp, bp                                  
    6A8F  cmp ax, 0x53                                
    6A92  mov word ptr [bp + 0xa], ax                 
    6A95  je L_6A9C                                   
    6A97  cmp ax, 0x56                                
    6A9A  jne L_6AB3                                  
L_6A9C:
    6A9C  mov ax, word ptr [bp + 0xe]                 
    6A9F  mov bx, 0x1e                                
    6AA2  imul bx                                     
    6AA4  mov bx, ax                                  
    6AA6  mov ax, word ptr [bp + 0xc]                 
    6AA9  shl ax, 1                                   
    6AAB  add bx, ax                                  
    6AAD  and word ptr [bx + 0x4438], 0xd03f          
L_6AB3:
    6AB3  mov ax, word ptr [bp + 0xa]                 
    6AB6  cmp ax, 0x53                                
    6AB9  je L_6AC0                                   
    6ABB  cmp ax, 0x48                                
    6ABE  jne L_6AD7                                  
L_6AC0:
    6AC0  mov ax, word ptr [bp + 0xe]                 
    6AC3  mov bx, 0x1e                                
    6AC6  imul bx                                     
    6AC8  mov bx, ax                                  
    6ACA  mov ax, word ptr [bp + 0xc]                 
    6ACD  shl ax, 1                                   
    6ACF  add bx, ax                                  
    6AD1  and word ptr [bx + 0x4438], 0xdfe0          
L_6AD7:
    6AD7  call sub_8B45                               
    6ADA  test ax, ax                                 
    6ADC  jne L_6B00                                  
    6ADE  mov ax, word ptr [bp + 0xe]                 
    6AE1  mov bx, 0x1e                                
    6AE4  imul bx                                     
    6AE6  mov bx, ax                                  
    6AE8  mov cx, word ptr [bp + 0xc]                 
    6AEB  shl cx, 1                                   
    6AED  mov word ptr [bp], bx                       
    6AF0  add bx, cx                                  
    6AF2  mov si, ax                                  
    6AF4  add si, cx                                  
    6AF6  mov ax, word ptr [si + 0x4438]              
    6AFA  mov word ptr [bx + 0x41e0], ax              
    6AFE  jmp L_6B20                                  
L_6B00:
    6B00  mov ax, word ptr [bp + 0xe]                 
    6B03  mov bx, 0x1e                                
    6B06  imul bx                                     
    6B08  mov bx, ax                                  
    6B0A  mov cx, word ptr [bp + 0xc]                 
    6B0D  shl cx, 1                                   
    6B0F  mov word ptr [bp], bx                       
    6B12  add bx, cx                                  
    6B14  mov si, ax                                  
    6B16  add si, cx                                  
    6B18  mov ax, word ptr [si + 0x4438]              
    6B1C  mov word ptr [bx + 0x430c], ax              
L_6B20:
    6B20  inc word ptr [bp + 0xe]                     
    6B23  jmp L_6A61                                  
L_6B26:
    6B26  inc word ptr [bp + 0xc]                     
    6B29  jmp L_6A53                                  
L_6B2C:
    6B2C  add sp, 0x10                                
    6B2F  pop bp                                      
    6B30  ret                                         

;----------------------------------------------------------------------------
sub_6B31:
    6B31  push bp                                     
    6B32  sub sp, 0xe                                 
    6B35  mov bp, sp                                  
    6B37  mov word ptr [bp + 0xa], 0                  
L_6B3C:
    6B3C  cmp word ptr [bp + 0xa], 0xf                
    6B40  jge L_6BA0                                  
    6B42  mov word ptr [bp + 0xc], 0                  
L_6B47:
    6B47  cmp word ptr [bp + 0xc], 0xa                
    6B4B  jge L_6B9B                                  
    6B4D  call sub_8B45                               
    6B50  test ax, ax                                 
    6B52  jne L_6B76                                  
    6B54  mov ax, word ptr [bp + 0xc]                 
    6B57  mov bx, 0x1e                                
    6B5A  imul bx                                     
    6B5C  mov bx, ax                                  
    6B5E  mov cx, word ptr [bp + 0xa]                 
    6B61  shl cx, 1                                   
    6B63  mov word ptr [bp], bx                       
    6B66  add bx, cx                                  
    6B68  mov si, ax                                  
    6B6A  add si, cx                                  
    6B6C  mov ax, word ptr [si + 0x41e0]              
    6B70  mov word ptr [bx + 0x4438], ax              
    6B74  jmp L_6B96                                  
L_6B76:
    6B76  mov ax, word ptr [bp + 0xc]                 
    6B79  mov bx, 0x1e                                
    6B7C  imul bx                                     
    6B7E  mov bx, ax                                  
    6B80  mov cx, word ptr [bp + 0xa]                 
    6B83  shl cx, 1                                   
    6B85  mov word ptr [bp], bx                       
    6B88  add bx, cx                                  
    6B8A  mov si, ax                                  
    6B8C  add si, cx                                  
    6B8E  mov ax, word ptr [si + 0x430c]              
    6B92  mov word ptr [bx + 0x4438], ax              
L_6B96:
    6B96  inc word ptr [bp + 0xc]                     
    6B99  jmp L_6B47                                  
L_6B9B:
    6B9B  inc word ptr [bp + 0xa]                     
    6B9E  jmp L_6B3C                                  
L_6BA0:
    6BA0  mov ax, 1                                   
    6BA3  push ax                                     
    6BA4  call sub_0540                               
    6BA7  mov sp, bp                                  
    6BA9  xor ax, ax                                  
    6BAB  push ax                                     
    6BAC  call sub_04E7                               
    6BAF  mov sp, bp                                  
    6BB1  xor ax, ax                                  
    6BB3  push ax                                     
    6BB4  call sub_054B                               
    6BB7  mov sp, bp                                  
    6BB9  call sub_8A65                               
    6BBC  push ax                                     
    6BBD  call sub_237A                               
    6BC0  mov sp, bp                                  
    6BC2  call sub_6C3E                               
    6BC5  add sp, 0xe                                 
    6BC8  pop bp                                      
    6BC9  ret                                         

;----------------------------------------------------------------------------
sub_6BCA:
    6BCA  push bp                                     
    6BCB  sub sp, 0xe                                 
    6BCE  mov bp, sp                                  
    6BD0  mov word ptr [bp + 0xa], 0                  
L_6BD5:
    6BD5  cmp word ptr [bp + 0xa], 0xf                
    6BD9  jge L_6C39                                  
    6BDB  mov word ptr [bp + 0xc], 0                  
L_6BE0:
    6BE0  cmp word ptr [bp + 0xc], 0xa                
    6BE4  jge L_6C34                                  
    6BE6  call sub_8B45                               
    6BE9  test ax, ax                                 
    6BEB  jne L_6C0F                                  
    6BED  mov ax, word ptr [bp + 0xc]                 
    6BF0  mov bx, 0x1e                                
    6BF3  imul bx                                     
    6BF5  mov bx, ax                                  
    6BF7  mov cx, word ptr [bp + 0xa]                 
    6BFA  shl cx, 1                                   
    6BFC  mov word ptr [bp], bx                       
    6BFF  add bx, cx                                  
    6C01  mov si, ax                                  
    6C03  add si, cx                                  
    6C05  mov ax, word ptr [si + 0x4438]              
    6C09  mov word ptr [bx + 0x41e0], ax              
    6C0D  jmp L_6C2F                                  
L_6C0F:
    6C0F  mov ax, word ptr [bp + 0xc]                 
    6C12  mov bx, 0x1e                                
    6C15  imul bx                                     
    6C17  mov bx, ax                                  
    6C19  mov cx, word ptr [bp + 0xa]                 
    6C1C  shl cx, 1                                   
    6C1E  mov word ptr [bp], bx                       
    6C21  add bx, cx                                  
    6C23  mov si, ax                                  
    6C25  add si, cx                                  
    6C27  mov ax, word ptr [si + 0x4438]              
    6C2B  mov word ptr [bx + 0x430c], ax              
L_6C2F:
    6C2F  inc word ptr [bp + 0xc]                     
    6C32  jmp L_6BE0                                  
L_6C34:
    6C34  inc word ptr [bp + 0xa]                     
    6C37  jmp L_6BD5                                  
L_6C39:
    6C39  add sp, 0xe                                 
    6C3C  pop bp                                      
    6C3D  ret                                         

;----------------------------------------------------------------------------
sub_6C3E:
    6C3E  push bp                                     
    6C3F  sub sp, 0x10                                
    6C42  mov bp, sp                                  
    6C44  mov word ptr [bp + 8], 0                    
L_6C49:
    6C49  cmp word ptr [bp + 8], 0xf                  
    6C4D  jl L_6C52                                   
    6C4F  jmp L_6DF9                                  
L_6C52:
    6C52  mov word ptr [bp + 0xa], 0                  
L_6C57:
    6C57  mov ax, word ptr [bp + 0xa]                 
    6C5A  cmp ax, 0xa                                 
    6C5D  jl L_6C62                                   
    6C5F  jmp L_6DF3                                  
L_6C62:
    6C62  mov ax, 0x1e                                
    6C65  imul word ptr [bp + 0xa]                    
    6C68  mov si, ax                                  
    6C6A  mov bx, word ptr [bp + 8]                   
    6C6D  shl bx, 1                                   
    6C6F  mov word ptr [bp], si                       
    6C72  add si, bx                                  
    6C74  mov cx, word ptr [si + 0x4438]              
    6C78  and cx, 0x2000                              
    6C7C  mov word ptr [bp + 4], bx                   
    6C7F  je L_6C84                                   
    6C81  jmp L_6DED                                  
L_6C84:
    6C84  mov ax, word ptr [bp + 8]                   
    6C87  mov cx, 0x14                                
    6C8A  imul cx                                     
    6C8C  add ax, 0xc                                 
    6C8F  mov word ptr [bp + 0xc], ax                 
    6C92  mov ax, word ptr [bp + 0xa]                 
    6C95  mov cx, 0x12                                
    6C98  imul cx                                     
    6C9A  add ax, 0x12                                
    6C9D  mov si, word ptr [bp]                       
    6CA0  add si, bx                                  
    6CA2  mov cx, word ptr [si + 0x4438]              
    6CA6  and cx, 0xfc0                               
    6CAA  cmp cx, 0xfc0                               
    6CAE  mov word ptr [bp + 0xe], ax                 
    6CB1  je L_6D15                                   
    6CB3  mov si, word ptr [bp]                       
    6CB6  add si, bx                                  
    6CB8  and word ptr [si + 0x4438], 0xd03f          
    6CBE  sub ax, 0xf                                 
    6CC1  push ax                                     
    6CC2  push word ptr [bp + 0xc]                    
    6CC5  call sub_22A2                               
    6CC8  mov sp, bp                                  
    6CCA  mov ax, word ptr [bp + 0xe]                 
    6CCD  sub ax, 0xc                                 
    6CD0  push ax                                     
    6CD1  push word ptr [bp + 0xc]                    
    6CD4  call sub_22A2                               
    6CD7  mov sp, bp                                  
    6CD9  mov ax, word ptr [bp + 0xe]                 
    6CDC  sub ax, 9                                   
    6CDF  push ax                                     
    6CE0  push word ptr [bp + 0xc]                    
    6CE3  call sub_22A2                               
    6CE6  mov sp, bp                                  
    6CE8  mov ax, word ptr [bp + 0xe]                 
    6CEB  sub ax, 6                                   
    6CEE  push ax                                     
    6CEF  push word ptr [bp + 0xc]                    
    6CF2  call sub_22A2                               
    6CF5  mov sp, bp                                  
    6CF7  mov ax, word ptr [bp + 0xe]                 
    6CFA  sub ax, 3                                   
    6CFD  push ax                                     
    6CFE  push word ptr [bp + 0xc]                    
    6D01  call sub_22A2                               
    6D04  mov sp, bp                                  
    6D06  mov ax, word ptr [bp + 0xe]                 
    6D09  add ax, 3                                   
    6D0C  push ax                                     
    6D0D  push word ptr [bp + 0xc]                    
    6D10  call sub_225C                               
    6D13  mov sp, bp                                  
L_6D15:
    6D15  mov ax, word ptr [bp + 0xa]                 
    6D18  mov bx, 0x1e                                
    6D1B  imul bx                                     
    6D1D  mov bx, ax                                  
    6D1F  mov cx, word ptr [bp + 8]                   
    6D22  shl cx, 1                                   
    6D24  mov word ptr [bp], bx                       
    6D27  add bx, cx                                  
    6D29  mov dx, word ptr [bx + 0x4438]              
    6D2D  and dx, 0x1f                                
    6D31  cmp dx, 0x1f                                
    6D34  mov word ptr [bp + 4], cx                   
    6D37  je L_6D8E                                   
    6D39  mov bx, ax                                  
    6D3B  add bx, cx                                  
    6D3D  and word ptr [bx + 0x4438], 0xdfe0          
    6D43  mov ax, word ptr [bp + 0xc]                 
    6D46  sub ax, 0x10                                
    6D49  push word ptr [bp + 0xe]                    
    6D4C  push ax                                     
    6D4D  call sub_21CC                               
    6D50  mov sp, bp                                  
    6D52  mov ax, word ptr [bp + 0xc]                 
    6D55  sub ax, 0xc                                 
    6D58  push word ptr [bp + 0xe]                    
    6D5B  push ax                                     
    6D5C  call sub_21CC                               
    6D5F  mov sp, bp                                  
    6D61  mov ax, word ptr [bp + 0xc]                 
    6D64  sub ax, 8                                   
    6D67  push word ptr [bp + 0xe]                    
    6D6A  push ax                                     
    6D6B  call sub_21CC                               
    6D6E  mov sp, bp                                  
    6D70  mov ax, word ptr [bp + 0xc]                 
    6D73  sub ax, 4                                   
    6D76  push word ptr [bp + 0xe]                    
    6D79  push ax                                     
    6D7A  call sub_21CC                               
    6D7D  mov sp, bp                                  
    6D7F  mov ax, word ptr [bp + 0xc]                 
    6D82  add ax, 4                                   
    6D85  push word ptr [bp + 0xe]                    
    6D88  push ax                                     
    6D89  call sub_2214                               
    6D8C  mov sp, bp                                  
L_6D8E:
    6D8E  mov ax, word ptr [bp + 8]                   
    6D91  cmp ax, 0xe                                 
    6D94  jge L_6DC0                                  
    6D96  mov ax, word ptr [bp + 0xa]                 
    6D99  mov bx, 0x1e                                
    6D9C  imul bx                                     
    6D9E  mov bx, ax                                  
    6DA0  mov ax, word ptr [bp + 8]                   
    6DA3  shl ax, 1                                   
    6DA5  inc ax                                      
    6DA6  inc ax                                      
    6DA7  add bx, ax                                  
    6DA9  mov ax, word ptr [bx + 0x4438]              
    6DAD  and ax, 0xfdf                               
    6DB0  cmp ax, 0xfdf                               
    6DB3  je L_6DC0                                   
    6DB5  push word ptr [bp + 0xe]                    
    6DB8  push word ptr [bp + 0xc]                    
    6DBB  call sub_21CC                               
    6DBE  mov sp, bp                                  
L_6DC0:
    6DC0  mov ax, word ptr [bp + 0xa]                 
    6DC3  cmp ax, 9                                   
    6DC6  jge L_6DED                                  
    6DC8  mov bx, 0x1e                                
    6DCB  imul bx                                     
    6DCD  mov bx, ax                                  
    6DCF  mov ax, word ptr [bp + 8]                   
    6DD2  shl ax, 1                                   
    6DD4  add bx, ax                                  
    6DD6  mov ax, word ptr [bx + 0x4456]              
    6DDA  and ax, 0xfdf                               
    6DDD  cmp ax, 0xfdf                               
    6DE0  je L_6DED                                   
    6DE2  push word ptr [bp + 0xe]                    
    6DE5  push word ptr [bp + 0xc]                    
    6DE8  call sub_22A2                               
    6DEB  mov sp, bp                                  
L_6DED:
    6DED  inc word ptr [bp + 0xa]                     
    6DF0  jmp L_6C57                                  
L_6DF3:
    6DF3  inc word ptr [bp + 8]                       
    6DF6  jmp L_6C49                                  
L_6DF9:
    6DF9  add sp, 0x10                                
    6DFC  pop bp                                      
    6DFD  ret                                         

;----------------------------------------------------------------------------
sub_6DFE:
    6DFE  push bp                                     
    6DFF  sub sp, 0x10                                
    6E02  mov bp, sp                                  
    6E04  mov ax, word ptr [bp + 0x14]                
    6E07  sub ax, 0xc                                 
    6E0A  mov word ptr [bp], ax                       
    6E0D  mov bx, 0x14                                
    6E10  cdq                                         
    6E11  idiv bx                                     
    6E13  mov word ptr [bp + 8], ax                   
    6E16  mov ax, word ptr [bp]                       
    6E19  cdq                                         
    6E1A  idiv bx                                     
    6E1C  mov word ptr [bp], dx                       
    6E1F  mov ax, word ptr [bp]                       
    6E22  mov bx, 4                                   
    6E25  cdq                                         
    6E26  idiv bx                                     
    6E28  mov bx, word ptr [bp + 0x16]                
    6E2B  sub bx, 0x12                                
    6E2E  mov word ptr [bp + 0xa], ax                 
    6E31  mov ax, bx                                  
    6E33  mov word ptr [bp], ax                       
    6E36  mov cx, 0x12                                
    6E39  cdq                                         
    6E3A  idiv cx                                     
    6E3C  mov word ptr [bp + 0xc], ax                 
    6E3F  mov ax, bx                                  
    6E41  cdq                                         
    6E42  idiv cx                                     
    6E44  mov word ptr [bp], dx                       
    6E47  mov ax, word ptr [bp]                       
    6E4A  mov bx, 3                                   
    6E4D  cdq                                         
    6E4E  idiv bx                                     
    6E50  mov word ptr [bp + 0xe], ax                 
    6E53  call sub_8A32                               
    6E56  mov ax, word ptr [bp + 0x18]                
    6E59  jmp L_71F4                                  
L_6E5C:
    6E5C  inc word ptr [bp + 8]                       
    6E5F  mov ax, word ptr [bp + 0xa]                 
    6E62  jmp L_6EEC                                  
L_6E65:
    6E65  mov ax, word ptr [bp + 0xc]                 
    6E68  mov bx, 0x1e                                
    6E6B  imul bx                                     
    6E6D  mov bx, ax                                  
    6E6F  mov ax, word ptr [bp + 8]                   
    6E72  shl ax, 1                                   
    6E74  add bx, ax                                  
    6E76  and word ptr [bx + 0x4438], 0xfffe          
    6E7C  jmp L_6EFA                                  
L_6E7E:
    6E7E  mov ax, word ptr [bp + 0xc]                 
    6E81  mov bx, 0x1e                                
    6E84  imul bx                                     
    6E86  mov bx, ax                                  
    6E88  mov ax, word ptr [bp + 8]                   
    6E8B  shl ax, 1                                   
    6E8D  add bx, ax                                  
    6E8F  and word ptr [bx + 0x4438], 0xfffd          
    6E95  jmp L_6EFA                                  
L_6E97:
    6E97  mov ax, word ptr [bp + 0xc]                 
    6E9A  mov bx, 0x1e                                
    6E9D  imul bx                                     
    6E9F  mov bx, ax                                  
    6EA1  mov ax, word ptr [bp + 8]                   
    6EA4  shl ax, 1                                   
    6EA6  add bx, ax                                  
    6EA8  and word ptr [bx + 0x4438], 0xfffb          
    6EAE  jmp L_6EFA                                  
L_6EB0:
    6EB0  mov ax, word ptr [bp + 0xc]                 
    6EB3  mov bx, 0x1e                                
    6EB6  imul bx                                     
    6EB8  mov bx, ax                                  
    6EBA  mov ax, word ptr [bp + 8]                   
    6EBD  shl ax, 1                                   
    6EBF  add bx, ax                                  
    6EC1  and word ptr [bx + 0x4438], 0xfff7          
    6EC7  jmp L_6EFA                                  
L_6EC9:
    6EC9  mov ax, word ptr [bp + 0xc]                 
    6ECC  mov bx, 0x1e                                
    6ECF  imul bx                                     
    6ED1  mov bx, ax                                  
    6ED3  mov ax, word ptr [bp + 8]                   
    6ED6  shl ax, 1                                   
    6ED8  add bx, ax                                  
    6EDA  and word ptr [bx + 0x4438], 0xffef          
    6EE0  jmp L_6EFA                                  
          ; jump table (switch at 6EF5, values 0..4, default L_6EFA)
          ;   case 0 -> L_6E65
          ;   case 1 -> L_6E7E
          ;   case 2 -> L_6E97
          ;   case 3 -> L_6EB0
          ;   case 4 -> L_6EC9
L_6EEC:
    6EEC  mov si, ax                                  
    6EEE  cmp si, 5                                   
    6EF1  jae L_6EFA                                  
    6EF3  shl si, 1                                   
    6EF5  jmp word ptr cs:[si + 0x6ee2]               
L_6EFA:
    6EFA  mov ax, word ptr [bp + 0xc]                 
    6EFD  mov bx, 0x1e                                
    6F00  imul bx                                     
    6F02  mov bx, ax                                  
    6F04  mov cx, word ptr [bp + 8]                   
    6F07  shl cx, 1                                   
    6F09  mov word ptr [bp], bx                       
    6F0C  add bx, cx                                  
    6F0E  mov dx, word ptr [bx + 0x4438]              
    6F12  and dx, 0x1f                                
    6F16  mov word ptr [bp + 4], cx                   
    6F19  je L_6F1E                                   
    6F1B  jmp L_7202                                  
L_6F1E:
    6F1E  mov bx, ax                                  
    6F20  add bx, cx                                  
    6F22  and word ptr [bx + 0x4438], 0xdfff          
    6F28  jmp L_7202                                  
L_6F2B:
    6F2B  mov ax, word ptr [bp + 0xa]                 
    6F2E  dec ax                                      
    6F2F  mov word ptr [bp + 0xa], ax                 
    6F32  jge L_6F3B                                  
    6F34  add word ptr [bp + 0xa], 5                  
    6F38  dec word ptr [bp + 8]                       
L_6F3B:
    6F3B  mov ax, word ptr [bp + 0xa]                 
    6F3E  jmp L_6FC8                                  
L_6F41:
    6F41  mov ax, word ptr [bp + 0xc]                 
    6F44  mov bx, 0x1e                                
    6F47  imul bx                                     
    6F49  mov bx, ax                                  
    6F4B  mov ax, word ptr [bp + 8]                   
    6F4E  shl ax, 1                                   
    6F50  add bx, ax                                  
    6F52  and word ptr [bx + 0x4438], 0xfffe          
    6F58  jmp L_6FD6                                  
L_6F5A:
    6F5A  mov ax, word ptr [bp + 0xc]                 
    6F5D  mov bx, 0x1e                                
    6F60  imul bx                                     
    6F62  mov bx, ax                                  
    6F64  mov ax, word ptr [bp + 8]                   
    6F67  shl ax, 1                                   
    6F69  add bx, ax                                  
    6F6B  and word ptr [bx + 0x4438], 0xfffd          
    6F71  jmp L_6FD6                                  
L_6F73:
    6F73  mov ax, word ptr [bp + 0xc]                 
    6F76  mov bx, 0x1e                                
    6F79  imul bx                                     
    6F7B  mov bx, ax                                  
    6F7D  mov ax, word ptr [bp + 8]                   
    6F80  shl ax, 1                                   
    6F82  add bx, ax                                  
    6F84  and word ptr [bx + 0x4438], 0xfffb          
    6F8A  jmp L_6FD6                                  
L_6F8C:
    6F8C  mov ax, word ptr [bp + 0xc]                 
    6F8F  mov bx, 0x1e                                
    6F92  imul bx                                     
    6F94  mov bx, ax                                  
    6F96  mov ax, word ptr [bp + 8]                   
    6F99  shl ax, 1                                   
    6F9B  add bx, ax                                  
    6F9D  and word ptr [bx + 0x4438], 0xfff7          
    6FA3  jmp L_6FD6                                  
L_6FA5:
    6FA5  mov ax, word ptr [bp + 0xc]                 
    6FA8  mov bx, 0x1e                                
    6FAB  imul bx                                     
    6FAD  mov bx, ax                                  
    6FAF  mov ax, word ptr [bp + 8]                   
    6FB2  shl ax, 1                                   
    6FB4  add bx, ax                                  
    6FB6  and word ptr [bx + 0x4438], 0xffef          
    6FBC  jmp L_6FD6                                  
          ; jump table (switch at 6FD1, values 0..4, default L_6FD6)
          ;   case 0 -> L_6F41
          ;   case 1 -> L_6F5A
          ;   case 2 -> L_6F73
          ;   case 3 -> L_6F8C
          ;   case 4 -> L_6FA5
L_6FC8:
    6FC8  mov si, ax                                  
    6FCA  cmp si, 5                                   
    6FCD  jae L_6FD6                                  
    6FCF  shl si, 1                                   
    6FD1  jmp word ptr cs:[si + 0x6fbe]               
L_6FD6:
    6FD6  mov ax, word ptr [bp + 0xc]                 
    6FD9  mov bx, 0x1e                                
    6FDC  imul bx                                     
    6FDE  mov bx, ax                                  
    6FE0  mov cx, word ptr [bp + 8]                   
    6FE3  shl cx, 1                                   
    6FE5  mov word ptr [bp], bx                       
    6FE8  add bx, cx                                  
    6FEA  mov dx, word ptr [bx + 0x4438]              
    6FEE  and dx, 0x1f                                
    6FF2  mov word ptr [bp + 4], cx                   
    6FF5  je L_6FFA                                   
    6FF7  jmp L_7202                                  
L_6FFA:
    6FFA  mov bx, ax                                  
    6FFC  add bx, cx                                  
    6FFE  and word ptr [bx + 0x4438], 0xdfff          
    7004  jmp L_7202                                  
L_7007:
    7007  mov ax, word ptr [bp + 0xe]                 
    700A  dec ax                                      
    700B  mov word ptr [bp + 0xe], ax                 
    700E  jge L_7017                                  
    7010  add word ptr [bp + 0xe], 6                  
    7014  dec word ptr [bp + 0xc]                     
L_7017:
    7017  mov ax, word ptr [bp + 0xe]                 
    701A  jmp L_70C0                                  
L_701D:
    701D  mov ax, word ptr [bp + 0xc]                 
    7020  mov bx, 0x1e                                
    7023  imul bx                                     
    7025  mov bx, ax                                  
    7027  mov ax, word ptr [bp + 8]                   
    702A  shl ax, 1                                   
    702C  add bx, ax                                  
    702E  and word ptr [bx + 0x4438], 0xffbf          
    7034  jmp L_70CE                                  
L_7037:
    7037  mov ax, word ptr [bp + 0xc]                 
    703A  mov bx, 0x1e                                
    703D  imul bx                                     
    703F  mov bx, ax                                  
    7041  mov ax, word ptr [bp + 8]                   
    7044  shl ax, 1                                   
    7046  add bx, ax                                  
    7048  and word ptr [bx + 0x4438], 0xff7f          
    704E  jmp L_70CE                                  
L_7050:
    7050  mov ax, word ptr [bp + 0xc]                 
    7053  mov bx, 0x1e                                
    7056  imul bx                                     
    7058  mov bx, ax                                  
    705A  mov ax, word ptr [bp + 8]                   
    705D  shl ax, 1                                   
    705F  add bx, ax                                  
    7061  and word ptr [bx + 0x4438], 0xfeff          
    7067  jmp L_70CE                                  
L_7069:
    7069  mov ax, word ptr [bp + 0xc]                 
    706C  mov bx, 0x1e                                
    706F  imul bx                                     
    7071  mov bx, ax                                  
    7073  mov ax, word ptr [bp + 8]                   
    7076  shl ax, 1                                   
    7078  add bx, ax                                  
    707A  and word ptr [bx + 0x4438], 0xfdff          
    7080  jmp L_70CE                                  
L_7082:
    7082  mov ax, word ptr [bp + 0xc]                 
    7085  mov bx, 0x1e                                
    7088  imul bx                                     
    708A  mov bx, ax                                  
    708C  mov ax, word ptr [bp + 8]                   
    708F  shl ax, 1                                   
    7091  add bx, ax                                  
    7093  and word ptr [bx + 0x4438], 0xfbff          
    7099  jmp L_70CE                                  
L_709B:
    709B  mov ax, word ptr [bp + 0xc]                 
    709E  mov bx, 0x1e                                
    70A1  imul bx                                     
    70A3  mov bx, ax                                  
    70A5  mov ax, word ptr [bp + 8]                   
    70A8  shl ax, 1                                   
    70AA  add bx, ax                                  
    70AC  and word ptr [bx + 0x4438], 0xf7ff          
    70B2  jmp L_70CE                                  
          ; jump table (switch at 70C9, values 0..5, default L_70CE)
          ;   case 0 -> L_701D
          ;   case 1 -> L_7037
          ;   case 2 -> L_7050
          ;   case 3 -> L_7069
          ;   case 4 -> L_7082
          ;   case 5 -> L_709B
L_70C0:
    70C0  mov si, ax                                  
    70C2  cmp si, 6                                   
    70C5  jae L_70CE                                  
    70C7  shl si, 1                                   
    70C9  jmp word ptr cs:[si + 0x70b4]               
L_70CE:
    70CE  mov ax, word ptr [bp + 0xc]                 
    70D1  mov bx, 0x1e                                
    70D4  imul bx                                     
    70D6  mov bx, ax                                  
    70D8  mov cx, word ptr [bp + 8]                   
    70DB  shl cx, 1                                   
    70DD  mov word ptr [bp], bx                       
    70E0  add bx, cx                                  
    70E2  mov dx, word ptr [bx + 0x4438]              
    70E6  and dx, 0xfc0                               
    70EA  mov word ptr [bp + 4], cx                   
    70ED  je L_70F2                                   
    70EF  jmp L_7202                                  
L_70F2:
    70F2  mov bx, ax                                  
    70F4  add bx, cx                                  
    70F6  and word ptr [bx + 0x4438], 0xdfff          
    70FC  jmp L_7202                                  
L_70FF:
    70FF  inc word ptr [bp + 0xc]                     
    7102  mov ax, word ptr [bp + 0xe]                 
    7105  jmp L_71AB                                  
L_7108:
    7108  mov ax, word ptr [bp + 0xc]                 
    710B  mov bx, 0x1e                                
    710E  imul bx                                     
    7110  mov bx, ax                                  
    7112  mov ax, word ptr [bp + 8]                   
    7115  shl ax, 1                                   
    7117  add bx, ax                                  
    7119  and word ptr [bx + 0x4438], 0xffbf          
    711F  jmp L_71B9                                  
L_7122:
    7122  mov ax, word ptr [bp + 0xc]                 
    7125  mov bx, 0x1e                                
    7128  imul bx                                     
    712A  mov bx, ax                                  
    712C  mov ax, word ptr [bp + 8]                   
    712F  shl ax, 1                                   
    7131  add bx, ax                                  
    7133  and word ptr [bx + 0x4438], 0xff7f          
    7139  jmp L_71B9                                  
L_713B:
    713B  mov ax, word ptr [bp + 0xc]                 
    713E  mov bx, 0x1e                                
    7141  imul bx                                     
    7143  mov bx, ax                                  
    7145  mov ax, word ptr [bp + 8]                   
    7148  shl ax, 1                                   
    714A  add bx, ax                                  
    714C  and word ptr [bx + 0x4438], 0xfeff          
    7152  jmp L_71B9                                  
L_7154:
    7154  mov ax, word ptr [bp + 0xc]                 
    7157  mov bx, 0x1e                                
    715A  imul bx                                     
    715C  mov bx, ax                                  
    715E  mov ax, word ptr [bp + 8]                   
    7161  shl ax, 1                                   
    7163  add bx, ax                                  
    7165  and word ptr [bx + 0x4438], 0xfdff          
    716B  jmp L_71B9                                  
L_716D:
    716D  mov ax, word ptr [bp + 0xc]                 
    7170  mov bx, 0x1e                                
    7173  imul bx                                     
    7175  mov bx, ax                                  
    7177  mov ax, word ptr [bp + 8]                   
    717A  shl ax, 1                                   
    717C  add bx, ax                                  
    717E  and word ptr [bx + 0x4438], 0xfbff          
    7184  jmp L_71B9                                  
L_7186:
    7186  mov ax, word ptr [bp + 0xc]                 
    7189  mov bx, 0x1e                                
    718C  imul bx                                     
    718E  mov bx, ax                                  
    7190  mov ax, word ptr [bp + 8]                   
    7193  shl ax, 1                                   
    7195  add bx, ax                                  
    7197  and word ptr [bx + 0x4438], 0xf7ff          
    719D  jmp L_71B9                                  
          ; jump table (switch at 71B4, values 0..5, default L_71B9)
          ;   case 0 -> L_7108
          ;   case 1 -> L_7122
          ;   case 2 -> L_713B
          ;   case 3 -> L_7154
          ;   case 4 -> L_716D
          ;   case 5 -> L_7186
L_71AB:
    71AB  mov si, ax                                  
    71AD  cmp si, 6                                   
    71B0  jae L_71B9                                  
    71B2  shl si, 1                                   
    71B4  jmp word ptr cs:[si + 0x719f]               
L_71B9:
    71B9  mov ax, word ptr [bp + 0xc]                 
    71BC  mov bx, 0x1e                                
    71BF  imul bx                                     
    71C1  mov bx, ax                                  
    71C3  mov cx, word ptr [bp + 8]                   
    71C6  shl cx, 1                                   
    71C8  mov word ptr [bp], bx                       
    71CB  add bx, cx                                  
    71CD  mov dx, word ptr [bx + 0x4438]              
    71D1  and dx, 0xfc0                               
    71D5  mov word ptr [bp + 4], cx                   
    71D8  jne L_7202                                  
    71DA  mov bx, ax                                  
    71DC  add bx, cx                                  
    71DE  and word ptr [bx + 0x4438], 0xdfff          
    71E4  jmp L_7202                                  
          ; jump table (switch at 71FD, values 0..6, default L_7202)
          ;   case 0 -> L_6E5C
          ;   case 1 -> L_7202
          ;   case 2 -> L_7007
          ;   case 3 -> L_7202
          ;   case 4 -> L_6F2B
          ;   case 5 -> L_7202
          ;   case 6 -> L_70FF
L_71F4:
    71F4  mov si, ax                                  
    71F6  cmp si, 7                                   
    71F9  jae L_7202                                  
    71FB  shl si, 1                                   
    71FD  jmp word ptr cs:[si + 0x71e6]               
L_7202:
    7202  add sp, 0x10                                
    7205  pop bp                                      
    7206  ret                                         

;----------------------------------------------------------------------------
sub_7207:
    7207  push bp                                     
    7208  sub sp, 4                                   
    720B  mov bp, sp                                  
    720D  mov ax, word ptr [bp + 0xa]                 
    7210  mov bx, 0x1e                                
    7213  imul bx                                     
    7215  mov bx, ax                                  
    7217  mov ax, word ptr [bp + 8]                   
    721A  shl ax, 1                                   
    721C  add bx, ax                                  
    721E  mov ax, word ptr [bx + 0x4438]              
    7222  add sp, 4                                   
    7225  pop bp                                      
    7226  ret                                         

;----------------------------------------------------------------------------
sub_7227:
    7227  push bp                                     
    7228  sub sp, 2                                   
    722B  mov bp, sp                                  
    722D  cmp word ptr [0x667], 0                     
    7232  je L_7247                                   
    7234  cmp word ptr [0x4566], 0                    
    7239  jne L_7247                                  
    723B  mov word ptr [0x4566], 1                    
    7241  mov word ptr [0x669], 0xffff                
L_7247:
    7247  cmp word ptr [0x667], 0                     
    724C  jne L_7267                                  
    724E  cmp word ptr [0x4566], 0                    
    7253  je L_7267                                   
    7255  mov word ptr [0x4566], 0                    
    725B  mov ax, 0x28                                
    725E  push ax                                     
    725F  call sub_7FD5                               
    7262  mov sp, bp                                  
    7264  call sub_7E7C                               
L_7267:
    7267  cmp word ptr [0x4566], 0                    
    726C  je L_72D2                                   
    726E  cmp word ptr [0x45d2], 0                    
    7273  jne L_72D2                                  
    7275  mov word ptr [0x4570], 0x7d00               
    727B  mov word ptr [0x456e], 0x28                 
    7281  cmp word ptr [0x669], 0                     
    7286  je L_728B                                   
    7288  call sub_7B02                               
L_728B:
    728B  call sub_779B                               
    728E  call sub_74EC                               
    7291  call sub_794A                               
    7294  call sub_74C7                               
    7297  call sub_782A                               
    729A  call sub_76D7                               
    729D  call sub_760B                               
    72A0  call sub_758F                               
    72A3  call sub_78AE                               
    72A6  call sub_744E                               
    72A9  call sub_7A1C                               
    72AC  call sub_765E                               
    72AF  cmp word ptr [0x4570], 0x7d00               
    72B5  je L_72BE                                   
    72B7  cmp word ptr [0x456e], 0x28                 
    72BC  je L_72C3                                   
L_72BE:
    72BE  call sub_7E7C                               
    72C1  jmp L_72C9                                  
L_72C3:
    72C3  call sub_7EB8                               
    72C6  call sub_7DD9                               
L_72C9:
    72C9  push word ptr [0x456e]                      
    72CD  call sub_7FA2                               
    72D0  mov sp, bp                                  
L_72D2:
    72D2  add sp, 2                                   
    72D5  pop bp                                      
    72D6  ret                                         

;----------------------------------------------------------------------------
sub_72D7:
    72D7  push bp                                     
    72D8  mov bp, sp                                  
    72DA  call sub_7441                               
    72DD  call sub_7564                               
    72E0  call sub_7582                               
    72E3  call sub_7A63                               
    72E6  call sub_7651                               
    72E9  call sub_7600                               
    72EC  call sub_74BC                               
    72EF  call sub_76C1                               
    72F2  call sub_76EC                               
    72F5  call sub_77FC                               
    72F8  call sub_7886                               
    72FB  call sub_7928                               
    72FE  call sub_7A00                               
    7301  pop bp                                      
    7302  ret                                         

;----------------------------------------------------------------------------
sub_7303:
    7303  push bp                                     
    7304  mov bp, sp                                  
    7306  xor ax, ax                                  
    7308  mov word ptr [0x45d2], ax                   
    730B  mov word ptr [0x45b8], ax                   
    730E  pop bp                                      
    730F  ret                                         

;----------------------------------------------------------------------------
sub_7310:
    7310  push bp                                     
    7311  sub sp, 4                                   
    7314  mov bp, sp                                  
    7316  call sub_72D7                               
    7319  mov ax, 1                                   
    731C  mov word ptr [0x45ba], 0                    
    7322  mov word ptr [0x45bc], 0x14                 
    7328  mov word ptr [0x45b8], ax                   
    732B  mov word ptr [0x45d2], ax                   
L_732E:
    732E  cmp word ptr [0x45b8], 0                    
    7333  je L_734C                                   
    7335  mov al, byte ptr [0x24e]                    
    7338  xor ah, ah                                  
    733A  cmp ax, word ptr [bp + 2]                   
    733D  je L_732E                                   
    733F  call sub_7351                               
    7342  mov al, byte ptr [0x24e]                    
    7345  xor ah, ah                                  
    7347  mov word ptr [bp + 2], ax                   
    734A  jmp L_732E                                  
L_734C:
    734C  add sp, 4                                   
    734F  pop bp                                      
    7350  ret                                         

;----------------------------------------------------------------------------
sub_7351:
    7351  push bp                                     
    7352  sub sp, 2                                   
    7355  mov bp, sp                                  
    7357  cmp word ptr [0x4566], 0                    
    735C  jne L_7361                                  
    735E  jmp L_741C                                  
L_7361:
    7361  mov ax, word ptr [0x45ba]                   
    7364  jmp L_73CC                                  
L_7366:
    7366  mov word ptr [0x456e], 0x8e8                
    736C  jmp L_73DA                                  
L_736E:
    736E  mov word ptr [0x456e], 0x712                
    7374  jmp L_73DA                                  
L_7376:
    7376  mov word ptr [0x456e], 0x5f2                
    737C  jmp L_73DA                                  
L_737E:
    737E  mov word ptr [0x456e], 0x7f0                
    7384  jmp L_73DA                                  
L_7386:
    7386  mov word ptr [0x456e], 0x6ac                
    738C  jmp L_73DA                                  
L_738E:
    738E  mov word ptr [0x456e], 0x54c                
    7394  jmp L_73DA                                  
L_7396:
    7396  mov word ptr [0x456e], 0x712                
    739C  jmp L_73DA                                  
L_739E:
    739E  mov word ptr [0x456e], 0x5f2                
    73A4  jmp L_73DA                                  
L_73A6:
    73A6  mov word ptr [0x456e], 0x4b8                
    73AC  jmp L_73DA                                  
L_73AE:
    73AE  mov word ptr [0x456e], 0x474                
    73B4  jmp L_73DA                                  
          ; jump table (switch at 73D5, values 0..10, default L_73DA)
          ;   case 0 -> L_7366
          ;   case 1 -> L_736E
          ;   case 2 -> L_7376
          ;   case 3 -> L_737E
          ;   case 4 -> L_7386
          ;   case 5 -> L_738E
          ;   case 6 -> L_7396
          ;   case 7 -> L_739E
          ;   case 8 -> L_73A6
          ;   case 9 -> L_73AE
          ;   case 10 -> L_73AE
L_73CC:
    73CC  mov si, ax                                  
    73CE  cmp si, 0xb                                 
    73D1  jae L_73DA                                  
    73D3  shl si, 1                                   
    73D5  jmp word ptr cs:[si + 0x73b6]               
L_73DA:
    73DA  mov ax, word ptr [0x456e]                   
    73DD  add ax, 0x23                                
    73E0  mov word ptr [0x4572], 0x32                 
    73E6  mov word ptr [0x4570], ax                   
    73E9  call sub_7EB8                               
    73EC  call sub_7DD9                               
    73EF  push word ptr [0x456e]                      
    73F3  call sub_7FA2                               
    73F6  mov sp, bp                                  
    73F8  mov ax, word ptr [0x45bc]                   
    73FB  test ax, ax                                 
    73FD  jle L_7405                                  
    73FF  dec word ptr [0x45bc]                       
    7403  jmp L_742B                                  
L_7405:
    7405  mov word ptr [0x45bc], 0x14                 
    740B  mov ax, word ptr [0x45ba]                   
    740E  inc ax                                      
    740F  cmp ax, 0xa                                 
    7412  mov word ptr [0x45ba], ax                   
    7415  jle L_742B                                  
    7417  call sub_7303                               
    741A  jmp L_742B                                  
L_741C:
    741C  mov ax, 0x64                                
    741F  push ax                                     
    7420  call sub_023F                               
    7423  mov sp, bp                                  
    7425  mov word ptr [0x45b8], 0                    
L_742B:
    742B  add sp, 2                                   
    742E  pop bp                                      
    742F  ret                                         

;----------------------------------------------------------------------------
sub_7430:
    7430  push bp                                     
    7431  mov bp, sp                                  
    7433  mov word ptr [0x4576], 0x3e8                
    7439  mov word ptr [0x4578], 1                    
    743F  pop bp                                      
    7440  ret                                         

;----------------------------------------------------------------------------
sub_7441:
    7441  push bp                                     
    7442  mov bp, sp                                  
    7444  xor ax, ax                                  
    7446  mov word ptr [0x457c], ax                   
    7449  mov word ptr [0x4578], ax                   
    744C  pop bp                                      
    744D  ret                                         

;----------------------------------------------------------------------------
sub_744E:
    744E  push bp                                     
    744F  sub sp, 2                                   
    7452  mov bp, sp                                  
    7454  cmp word ptr [0x4578], 0                    
    7459  je L_7492                                   
    745B  mov ax, word ptr [0x457c]                   
    745E  cmp ax, 1                                   
    7461  jge L_7476                                  
    7463  inc word ptr [0x457c]                       
    7467  cmp word ptr [0x457a], 0                    
    746C  je L_7492                                   
    746E  mov ax, word ptr [0x4576]                   
    7471  mov word ptr [0x456e], ax                   
    7474  jmp L_7492                                  
L_7476:
    7476  xor ax, ax                                  
    7478  mov word ptr [0x457c], ax                   
    747B  cmp word ptr [0x457a], 0                    
    7480  je L_748C                                   
    7482  add word ptr [0x4576], 0x32                 
    7487  mov word ptr [0x457a], ax                   
    748A  jmp L_7492                                  
L_748C:
    748C  mov word ptr [0x457a], 1                    
L_7492:
    7492  add sp, 2                                   
    7495  pop bp                                      
    7496  ret                                         

;----------------------------------------------------------------------------
sub_7497:
    7497  push bp                                     
    7498  sub sp, 2                                   
    749B  mov bp, sp                                  
    749D  mov word ptr [0x4596], 3                    
    74A3  cmp word ptr [0x4598], 0x3a98               
    74A9  jge L_74B1                                  
    74AB  mov word ptr [0x4598], 0x3a98               
L_74B1:
    74B1  mov word ptr [0x4594], 1                    
    74B7  add sp, 2                                   
    74BA  pop bp                                      
    74BB  ret                                         

;----------------------------------------------------------------------------
sub_74BC:
    74BC  push bp                                     
    74BD  mov bp, sp                                  
    74BF  mov word ptr [0x4594], 0                    
    74C5  pop bp                                      
    74C6  ret                                         

;----------------------------------------------------------------------------
sub_74C7:
    74C7  push bp                                     
    74C8  mov bp, sp                                  
    74CA  cmp word ptr [0x4594], 0                    
    74CF  je L_74EA                                   
    74D1  mov ax, word ptr [0x4596]                   
    74D4  test ax, ax                                 
    74D6  je L_74E4                                   
    74D8  dec word ptr [0x4596]                       
    74DC  mov ax, word ptr [0x4598]                   
    74DF  mov word ptr [0x456e], ax                   
    74E2  jmp L_74EA                                  
L_74E4:
    74E4  mov word ptr [0x4594], 0                    
L_74EA:
    74EA  pop bp                                      
    74EB  ret                                         

;----------------------------------------------------------------------------
sub_74EC:
    74EC  push bp                                     
    74ED  sub sp, 2                                   
    74F0  mov bp, sp                                  
    74F2  cmp word ptr [0x457e], 0                    
    74F7  je L_7554                                   
    74F9  mov ax, word ptr [0x4580]                   
    74FC  inc ax                                      
    74FD  cmp ax, 0x3f                                
    7500  mov word ptr [0x4580], ax                   
    7503  jle L_750B                                  
    7505  mov word ptr [0x4580], 0                    
L_750B:
    750B  mov ax, word ptr [0x4580]                   
    750E  jmp L_7540                                  
L_7510:
    7510  mov word ptr [0x456e], 0x7d0                
    7516  jmp L_7554                                  
L_7518:
    7518  mov word ptr [0x456e], 0x9c4                
    751E  jmp L_7554                                  
L_7520:
    7520  mov word ptr [0x456e], 0xbb8                
    7526  jmp L_7554                                  
L_7528:
    7528  mov word ptr [0x456e], 0x9c4                
    752E  jmp L_7554                                  
          ; value table (switch at 754A)
          ;   case 48 -> L_7528
          ;   case 32 -> L_7520
          ;   case 16 -> L_7518
          ;   case 0 -> L_7510
L_7540:
    7540  mov si, 0xc                                 
L_7543:
    7543  cmp ax, word ptr cs:[si + 0x7530]           
    7548  jne L_754F                                  
    754A  jmp word ptr cs:[si + 0x7532]               
L_754F:
    754F  sub si, 4                                   
    7552  jns L_7543                                  
L_7554:
    7554  add sp, 2                                   
    7557  pop bp                                      
    7558  ret                                         

;----------------------------------------------------------------------------
sub_7559:
    7559  push bp                                     
    755A  mov bp, sp                                  
    755C  mov word ptr [0x457e], 1                    
    7562  pop bp                                      
    7563  ret                                         

;----------------------------------------------------------------------------
sub_7564:
    7564  push bp                                     
    7565  mov bp, sp                                  
    7567  xor ax, ax                                  
    7569  mov word ptr [0x4580], ax                   
    756C  mov word ptr [0x457e], ax                   
    756F  pop bp                                      
    7570  ret                                         

;----------------------------------------------------------------------------
sub_7571:
    7571  push bp                                     
    7572  mov bp, sp                                  
    7574  mov word ptr [0x4584], 0x1f4                
    757A  mov word ptr [0x4582], 1                    
    7580  pop bp                                      
    7581  ret                                         

;----------------------------------------------------------------------------
sub_7582:
    7582  push bp                                     
    7583  mov bp, sp                                  
    7585  xor ax, ax                                  
    7587  mov word ptr [0x4586], ax                   
    758A  mov word ptr [0x4582], ax                   
    758D  pop bp                                      
    758E  ret                                         

;----------------------------------------------------------------------------
sub_758F:
    758F  push bp                                     
    7590  sub sp, 4                                   
    7593  mov bp, sp                                  
    7595  cmp word ptr [0x4582], 0                    
    759A  je L_75E1                                   
    759C  cmp word ptr [0x4586], 1                    
    75A1  jne L_75DD                                  
    75A3  mov word ptr [0x4586], 0                    
    75A9  mov ax, word ptr [0x4584]                   
    75AC  mov bx, 0x37                                
    75AF  cdq                                         
    75B0  idiv bx                                     
    75B2  mov bx, word ptr [0x4584]                   
    75B6  add bx, ax                                  
    75B8  mov cl, 3                                   
    75BA  mov word ptr [0x4584], bx                   
    75BE  sar bx, cl                                  
    75C0  push bx                                     
    75C1  call sub_177F                               
    75C4  mov sp, bp                                  
    75C6  mov bx, word ptr [0x4584]                   
    75CA  add bx, ax                                  
    75CC  cmp word ptr [0x4584], 0x7530               
    75D2  mov word ptr [0x456e], bx                   
    75D6  jle L_75E1                                  
    75D8  call sub_7582                               
    75DB  jmp L_75E1                                  
L_75DD:
    75DD  inc word ptr [0x4586]                       
L_75E1:
    75E1  add sp, 4                                   
    75E4  pop bp                                      
    75E5  ret                                         

;----------------------------------------------------------------------------
sub_75E6:
    75E6  push bp                                     
    75E7  mov bp, sp                                  
    75E9  mov word ptr [0x4590], 0x5dc                
    75EF  mov word ptr [0x4592], 0xa                  
    75F5  mov word ptr [0x458e], 1                    
    75FB  call sub_7582                               
    75FE  pop bp                                      
    75FF  ret                                         

;----------------------------------------------------------------------------
sub_7600:
    7600  push bp                                     
    7601  mov bp, sp                                  
    7603  mov word ptr [0x458e], 0                    
    7609  pop bp                                      
    760A  ret                                         

;----------------------------------------------------------------------------
sub_760B:
    760B  push bp                                     
    760C  sub sp, 2                                   
    760F  mov bp, sp                                  
    7611  cmp word ptr [0x458e], 0                    
    7616  je L_7641                                   
    7618  mov ax, word ptr [0x4592]                   
    761B  test ax, ax                                 
    761D  je L_763B                                   
    761F  mov cl, 3                                   
    7621  mov bx, word ptr [0x4590]                   
    7625  sar bx, cl                                  
    7627  mov cx, word ptr [0x4590]                   
    762B  sub cx, bx                                  
    762D  dec word ptr [0x4592]                       
    7631  mov word ptr [0x456e], cx                   
    7635  mov word ptr [0x4590], cx                   
    7639  jmp L_7641                                  
L_763B:
    763B  mov word ptr [0x458e], 0                    
L_7641:
    7641  add sp, 2                                   
    7644  pop bp                                      
    7645  ret                                         

;----------------------------------------------------------------------------
sub_7646:
    7646  push bp                                     
    7647  mov bp, sp                                  
    7649  mov word ptr [0x4588], 1                    
    764F  pop bp                                      
    7650  ret                                         

;----------------------------------------------------------------------------
sub_7651:
    7651  push bp                                     
    7652  mov bp, sp                                  
    7654  xor ax, ax                                  
    7656  mov word ptr [0x458a], ax                   
    7659  mov word ptr [0x4588], ax                   
    765C  pop bp                                      
    765D  ret                                         

;----------------------------------------------------------------------------
sub_765E:
    765E  push bp                                     
    765F  sub sp, 2                                   
    7662  mov bp, sp                                  
    7664  cmp word ptr [0x4588], 0                    
    7669  je L_76BC                                   
    766B  mov ax, word ptr [0x458a]                   
    766E  inc ax                                      
    766F  cmp ax, 0xf                                 
    7672  mov word ptr [0x458a], ax                   
    7675  jle L_767D                                  
    7677  mov word ptr [0x458a], 0                    
L_767D:
    767D  mov ax, word ptr [0x458a]                   
    7680  jmp L_76AE                                  
L_7682:
    7682  mov word ptr [0x456e], 0x4ce                
    7688  jmp L_76BC                                  
L_768A:
    768A  mov word ptr [0x456e], 0x5e9                
    7690  jmp L_76BC                                  
          ; jump table (switch at 76B7, values 0..13, default L_76BC)
          ;   case 0 -> L_7682
          ;   case 1 -> L_7682
          ;   case 2 -> L_7682
          ;   case 3 -> L_7682
          ;   case 4 -> L_7682
          ;   case 5 -> L_7682
          ;   case 6 -> L_76BC
          ;   case 7 -> L_76BC
          ;   case 8 -> L_768A
          ;   case 9 -> L_768A
          ;   case 10 -> L_768A
          ;   case 11 -> L_768A
          ;   case 12 -> L_768A
          ;   case 13 -> L_768A
L_76AE:
    76AE  mov si, ax                                  
    76B0  cmp si, 0xe                                 
    76B3  jae L_76BC                                  
    76B5  shl si, 1                                   
    76B7  jmp word ptr cs:[si + 0x7692]               
L_76BC:
    76BC  add sp, 2                                   
    76BF  pop bp                                      
    76C0  ret                                         

;----------------------------------------------------------------------------
sub_76C1:
    76C1  push bp                                     
    76C2  mov bp, sp                                  
    76C4  mov word ptr [0x459c], 0                    
    76CA  pop bp                                      
    76CB  ret                                         

;----------------------------------------------------------------------------
sub_76CC:
    76CC  push bp                                     
    76CD  mov bp, sp                                  
    76CF  mov word ptr [0x459c], 1                    
    76D5  pop bp                                      
    76D6  ret                                         

;----------------------------------------------------------------------------
sub_76D7:
    76D7  push bp                                     
    76D8  mov bp, sp                                  
    76DA  cmp word ptr [0x459c], 0                    
    76DF  je L_76EA                                   
    76E1  mov word ptr [0x456e], 0x3e8                
    76E7  call sub_76C1                               
L_76EA:
    76EA  pop bp                                      
    76EB  ret                                         

;----------------------------------------------------------------------------
sub_76EC:
    76EC  push bp                                     
    76ED  mov bp, sp                                  
    76EF  mov word ptr [0x45a0], 0                    
    76F5  pop bp                                      
    76F6  ret                                         

;----------------------------------------------------------------------------
sub_76F7:
    76F7  push bp                                     
    76F8  mov bp, sp                                  
    76FA  cmp word ptr [bp + 4], 0                    
    76FE  jne L_7703                                  
    7700  jmp L_7781                                  
L_7703:
    7703  mov ax, word ptr [0x45a2]                   
    7706  jmp L_776B                                  
L_7708:
    7708  mov word ptr [0x45a2], 0x7f0                
    770E  jmp L_7787                                  
L_7710:
    7710  mov word ptr [0x45a2], 0x712                
    7716  jmp L_7787                                  
L_7718:
    7718  mov word ptr [0x45a2], 0x6ac                
    771E  jmp L_7787                                  
L_7720:
    7720  mov word ptr [0x45a2], 0x5f2                
    7726  jmp L_7787                                  
L_7728:
    7728  mov word ptr [0x45a2], 0x54c                
    772E  jmp L_7787                                  
L_7730:
    7730  mov word ptr [0x45a2], 0x4b8                
    7736  jmp L_7787                                  
L_7738:
    7738  mov word ptr [0x45a2], 0x474                
    773E  call sub_68BB                               
    7741  jmp L_7787                                  
L_7743:
    7743  mov word ptr [0x45a2], 0x8e8                
    7749  jmp L_7787                                  
          ; value table (switch at 7775)
          ;   case 1140 -> L_7743
          ;   case 1208 -> L_7738
          ;   case 1356 -> L_7730
          ;   case 1522 -> L_7728
          ;   case 1708 -> L_7720
          ;   case 1810 -> L_7718
          ;   case 2032 -> L_7710
          ;   case 2280 -> L_7708
L_776B:
    776B  mov si, 0x1c                                
L_776E:
    776E  cmp ax, word ptr cs:[si + 0x774b]           
    7773  jne L_777A                                  
    7775  jmp word ptr cs:[si + 0x774d]               
L_777A:
    777A  sub si, 4                                   
    777D  jns L_776E                                  
L_777F:
    777F  jmp L_7787                                  
L_7781:
    7781  mov word ptr [0x45a2], 0x8e8                
L_7787:
    7787  mov word ptr [0x459e], 7                    
    778D  mov word ptr [0x45a4], 0                    
    7793  mov word ptr [0x45a0], 1                    
    7799  pop bp                                      
    779A  ret                                         

;----------------------------------------------------------------------------
sub_779B:
    779B  push bp                                     
    779C  sub sp, 2                                   
    779F  mov bp, sp                                  
    77A1  cmp word ptr [0x45a0], 0                    
    77A6  je L_77F7                                   
    77A8  cmp word ptr [0x459e], 0                    
    77AD  je L_77F4                                   
    77AF  mov ax, word ptr [0x45a4]                   
    77B2  jmp L_77CE                                  
L_77B4:
    77B4  mov ax, word ptr [0x45a2]                   
    77B7  mov word ptr [0x456e], ax                   
    77BA  jmp L_77DC                                  
L_77BC:
    77BC  jmp L_77DC                                  
          ; jump table (switch at 77D7, values 0..7, default L_77DC)
          ;   case 0 -> L_77B4
          ;   case 1 -> L_77B4
          ;   case 2 -> L_77BC
          ;   case 3 -> L_77BC
          ;   case 4 -> L_77BC
          ;   case 5 -> L_77BC
          ;   case 6 -> L_77BC
          ;   case 7 -> L_77BC
L_77CE:
    77CE  mov si, ax                                  
    77D0  cmp si, 8                                   
    77D3  jae L_77DC                                  
    77D5  shl si, 1                                   
    77D7  jmp word ptr cs:[si + 0x77be]               
L_77DC:
    77DC  mov ax, word ptr [0x45a4]                   
    77DF  inc ax                                      
    77E0  cmp ax, 7                                   
    77E3  mov word ptr [0x45a4], ax                   
    77E6  jle L_77F7                                  
    77E8  mov word ptr [0x45a4], 0                    
    77EE  dec word ptr [0x459e]                       
    77F2  jmp L_77F7                                  
L_77F4:
    77F4  call sub_76EC                               
L_77F7:
    77F7  add sp, 2                                   
    77FA  pop bp                                      
    77FB  ret                                         

;----------------------------------------------------------------------------
sub_77FC:
    77FC  push bp                                     
    77FD  mov bp, sp                                  
    77FF  mov word ptr [0x45be], 0                    
    7805  pop bp                                      
    7806  ret                                         

;----------------------------------------------------------------------------
sub_7807:
    7807  push bp                                     
    7808  mov bp, sp                                  
    780A  mov word ptr [0x45c2], 0x1f4                
    7810  mov word ptr [0x45c4], 0xfa0                
    7816  mov word ptr [0x45c6], 0x1e                 
    781C  mov word ptr [0x45c0], 0                    
    7822  mov word ptr [0x45be], 1                    
    7828  pop bp                                      
    7829  ret                                         

;----------------------------------------------------------------------------
sub_782A:
    782A  push bp                                     
    782B  sub sp, 2                                   
    782E  mov bp, sp                                  
    7830  cmp word ptr [0x45be], 0                    
    7835  je L_7881                                   
    7837  mov ax, word ptr [0x45c6]                   
    783A  test ax, ax                                 
    783C  je L_7844                                   
    783E  dec word ptr [0x45c6]                       
    7842  jmp L_784A                                  
L_7844:
    7844  mov word ptr [0x45be], 0                    
L_784A:
    784A  cmp word ptr [0x45c0], 0                    
    784F  je L_785F                                   
    7851  mov word ptr [0x45c0], 0                    
    7857  mov ax, word ptr [0x45c2]                   
    785A  mov word ptr [0x456e], ax                   
    785D  jmp L_786B                                  
L_785F:
    785F  mov word ptr [0x45c0], 1                    
    7865  mov ax, word ptr [0x45c4]                   
    7868  mov word ptr [0x456e], ax                   
L_786B:
    786B  mov cl, 4                                   
    786D  mov ax, word ptr [0x45c2]                   
    7870  sar ax, cl                                  
    7872  add word ptr [0x45c2], ax                   
    7876  mov cl, 4                                   
    7878  mov ax, word ptr [0x45c4]                   
    787B  sar ax, cl                                  
    787D  sub word ptr [0x45c4], ax                   
L_7881:
    7881  add sp, 2                                   
    7884  pop bp                                      
    7885  ret                                         

;----------------------------------------------------------------------------
sub_7886:
    7886  push bp                                     
    7887  mov bp, sp                                  
    7889  mov word ptr [0x45a6], 0                    
    788F  pop bp                                      
    7890  ret                                         

;----------------------------------------------------------------------------
sub_7891:
    7891  push bp                                     
    7892  mov bp, sp                                  
    7894  mov word ptr [0x45aa], 0x14                 
    789A  mov word ptr [0x45ac], 3                    
    78A0  mov word ptr [0x45a8], 0x7d0                
    78A6  mov word ptr [0x45a6], 1                    
    78AC  pop bp                                      
    78AD  ret                                         

;----------------------------------------------------------------------------
sub_78AE:
    78AE  push bp                                     
    78AF  sub sp, 2                                   
    78B2  mov bp, sp                                  
    78B4  cmp word ptr [0x45a6], 0                    
    78B9  je L_7923                                   
    78BB  cmp word ptr [0x45ac], 0                    
    78C0  je L_791D                                   
    78C2  mov ax, word ptr [0x45aa]                   
    78C5  test ax, ax                                 
    78C7  je L_790B                                   
    78C9  mov bx, 4                                   
    78CC  cdq                                         
    78CD  idiv bx                                     
    78CF  dec dx                                      
    78D0  jne L_78DA                                  
    78D2  mov bx, word ptr [0x45a8]                   
    78D6  mov word ptr [0x456e], bx                   
L_78DA:
    78DA  mov ax, word ptr [0x45aa]                   
    78DD  mov bx, 4                                   
    78E0  cdq                                         
    78E1  idiv bx                                     
    78E3  cmp dx, 3                                   
    78E6  jne L_78FA                                  
    78E8  mov cl, 4                                   
    78EA  mov bx, word ptr [0x45a8]                   
    78EE  sar bx, cl                                  
    78F0  mov dx, word ptr [0x45a8]                   
    78F4  sub dx, bx                                  
    78F6  mov word ptr [0x456e], dx                   
L_78FA:
    78FA  dec word ptr [0x45aa]                       
    78FE  mov cl, 4                                   
    7900  mov ax, word ptr [0x45a8]                   
    7903  sar ax, cl                                  
    7905  sub word ptr [0x45a8], ax                   
    7909  jmp L_7923                                  
L_790B:
    790B  mov word ptr [0x45aa], 0x14                 
    7911  dec word ptr [0x45ac]                       
    7915  mov word ptr [0x45a8], 0x7d0                
    791B  jmp L_7923                                  
L_791D:
    791D  mov word ptr [0x45a6], 0                    
L_7923:
    7923  add sp, 2                                   
    7926  pop bp                                      
    7927  ret                                         

;----------------------------------------------------------------------------
sub_7928:
    7928  push bp                                     
    7929  mov bp, sp                                  
    792B  mov word ptr [0x45ae], 0                    
    7931  pop bp                                      
    7932  ret                                         

;----------------------------------------------------------------------------
sub_7933:
    7933  push bp                                     
    7934  mov bp, sp                                  
    7936  mov word ptr [0x45b0], 0                    
    793C  mov word ptr [0x45b2], 0x3e8                
    7942  mov word ptr [0x45ae], 1                    
    7948  pop bp                                      
    7949  ret                                         

;----------------------------------------------------------------------------
sub_794A:
    794A  push bp                                     
    794B  sub sp, 2                                   
    794E  mov bp, sp                                  
    7950  cmp word ptr [0x45ae], 0                    
    7955  jne L_795A                                  
    7957  jmp L_79FB                                  
L_795A:
    795A  mov ax, word ptr [0x45b0]                   
    795D  inc ax                                      
    795E  mov word ptr [0x45b0], ax                   
    7961  jmp L_79CA                                  
L_7963:
    7963  call sub_7A63                               
    7966  mov word ptr [0x45b2], 0x4a38               
    796C  jmp L_79DD                                  
L_796E:
    796E  mov word ptr [0x45b2], 0x4650               
    7974  jmp L_79DD                                  
L_7976:
    7976  mov word ptr [0x45b2], 0x4268               
    797C  jmp L_79DD                                  
L_797E:
    797E  mov word ptr [0x45b2], 0x3e80               
    7984  jmp L_79DD                                  
L_7986:
    7986  mov word ptr [0x45b2], 0x3a98               
    798C  jmp L_79DD                                  
L_798E:
    798E  mov word ptr [0x45b2], 0x36b0               
    7994  jmp L_79DD                                  
L_7996:
    7996  mov word ptr [0x45b2], 0x32c8               
    799C  jmp L_79DD                                  
L_799E:
    799E  mov word ptr [0x45b2], 0x2ee0               
    79A4  jmp L_79DD                                  
L_79A6:
    79A6  mov word ptr [0x45b2], 0x2af8               
    79AC  jmp L_79DD                                  
L_79AE:
    79AE  mov word ptr [0x45b2], 0x2710               
    79B4  jmp L_79DD                                  
          ; jump table (switch at 79D8, values 1..10, default L_79DD)
          ;   case 1 -> L_7963
          ;   case 2 -> L_796E
          ;   case 3 -> L_7976
          ;   case 4 -> L_797E
          ;   case 5 -> L_7986
          ;   case 6 -> L_798E
          ;   case 7 -> L_7996
          ;   case 8 -> L_799E
          ;   case 9 -> L_79A6
          ;   case 10 -> L_79AE
L_79CA:
    79CA  mov si, ax                                  
    79CC  sub si, 1                                   
    79CF  jb L_79DD                                   
    79D1  cmp si, 0xa                                 
    79D4  jae L_79DD                                  
    79D6  shl si, 1                                   
    79D8  jmp word ptr cs:[si + 0x79b6]               
L_79DD:
    79DD  cmp word ptr [0x45b0], 0xa                  
    79E2  jle L_79EA                                  
    79E4  add word ptr [0x45b2], 0x1f4                
L_79EA:
    79EA  cmp word ptr [0x45b2], 0x7530               
    79F0  jle L_79F5                                  
    79F2  call sub_7928                               
L_79F5:
    79F5  mov ax, word ptr [0x45b2]                   
    79F8  mov word ptr [0x456e], ax                   
L_79FB:
    79FB  add sp, 2                                   
    79FE  pop bp                                      
    79FF  ret                                         

;----------------------------------------------------------------------------
sub_7A00:
    7A00  push bp                                     
    7A01  mov bp, sp                                  
    7A03  mov word ptr [0x45b4], 0                    
    7A09  pop bp                                      
    7A0A  ret                                         

;----------------------------------------------------------------------------
sub_7A0B:
    7A0B  push bp                                     
    7A0C  mov bp, sp                                  
    7A0E  mov word ptr [0x45b6], 0x60                 
    7A14  mov word ptr [0x45b4], 1                    
    7A1A  pop bp                                      
    7A1B  ret                                         

;----------------------------------------------------------------------------
sub_7A1C:
    7A1C  push bp                                     
    7A1D  sub sp, 2                                   
    7A20  mov bp, sp                                  
    7A22  cmp word ptr [0x45b4], 0                    
    7A27  je L_7A5E                                   
    7A29  mov ax, word ptr [0x45b6]                   
    7A2C  mov bx, 3                                   
    7A2F  cdq                                         
    7A30  idiv bx                                     
    7A32  mov bx, 2                                   
    7A35  cdq                                         
    7A36  idiv bx                                     
    7A38  test dx, dx                                 
    7A3A  je L_7A4C                                   
    7A3C  mov bx, word ptr [0x45b6]                   
    7A40  shl bx, 1                                   
    7A42  shl bx, 1                                   
    7A44  add bx, 0x258                               
    7A48  mov word ptr [0x456e], bx                   
L_7A4C:
    7A4C  mov ax, word ptr [0x45b6]                   
    7A4F  dec ax                                      
    7A50  cmp ax, 1                                   
    7A53  mov word ptr [0x45b6], ax                   
    7A56  jge L_7A5E                                  
    7A58  mov word ptr [0x45b4], 0                    
L_7A5E:
    7A5E  add sp, 2                                   
    7A61  pop bp                                      
    7A62  ret                                         

;----------------------------------------------------------------------------
sub_7A63:
    7A63  push bp                                     
    7A64  mov bp, sp                                  
    7A66  xor ax, ax                                  
    7A68  mov word ptr [0x45c8], ax                   
    7A6B  mov word ptr [0x45d0], ax                   
    7A6E  pop bp                                      
    7A6F  ret                                         

;----------------------------------------------------------------------------
sub_7A70:
    7A70  push bp                                     
    7A71  sub sp, 2                                   
    7A74  mov bp, sp                                  
    7A76  mov ax, word ptr [bp + 6]                   
    7A79  xor bx, bx                                  
    7A7B  mov word ptr [0x45ca], ax                   
    7A7E  mov word ptr [0x45c8], bx                   
    7A82  mov word ptr [0x45cc], bx                   
    7A86  jmp L_7ADF                                  
L_7A88:
    7A88  mov word ptr [0x45d4], 0x32                 
    7A8E  mov ax, 0x14                                
    7A91  mov word ptr [0x45da], 0xa                  
    7A97  mov word ptr [0x45de], 4                    
    7A9D  mov word ptr [0x45d8], ax                   
    7AA0  mov word ptr [0x45d6], ax                   
    7AA3  jmp L_7AEE                                  
L_7AA5:
    7AA5  mov ax, 0x32                                
    7AA8  mov word ptr [0x45d8], 8                    
    7AAE  mov word ptr [0x45da], 0xf                  
    7AB4  mov word ptr [0x45de], 1                    
    7ABA  mov word ptr [0x45d6], ax                   
    7ABD  mov word ptr [0x45d4], ax                   
    7AC0  jmp L_7AEE                                  
L_7AC2:
    7AC2  mov ax, 0x32                                
    7AC5  mov word ptr [0x45d8], 0x19                 
    7ACB  mov word ptr [0x45da], 5                    
    7AD1  mov word ptr [0x45de], 1                    
    7AD7  mov word ptr [0x45d6], ax                   
    7ADA  mov word ptr [0x45d4], ax                   
    7ADD  jmp L_7AEE                                  
L_7ADF:
    7ADF  cmp ax, 2                                   
    7AE2  je L_7AC2                                   
    7AE4  cmp ax, 1                                   
    7AE7  je L_7AA5                                   
    7AE9  cmp ax, 0                                   
    7AEC  je L_7A88                                   
L_7AEE:
    7AEE  mov word ptr [0x45d0], 1                    
    7AF4  cmp word ptr [bp + 6], 2                    
    7AF8  jne L_7AFD                                  
    7AFA  call sub_7928                               
L_7AFD:
    7AFD  add sp, 2                                   
    7B00  pop bp                                      
    7B01  ret                                         

;----------------------------------------------------------------------------
sub_7B02:
    7B02  push bp                                     
    7B03  sub sp, 4                                   
    7B06  mov bp, sp                                  
    7B08  cmp word ptr [0x45d0], 0                    
    7B0D  jne L_7B12                                  
    7B0F  jmp L_7CAE                                  
L_7B12:
    7B12  mov ax, word ptr [0x45cc]                   
    7B15  test ax, ax                                 
    7B17  je L_7B20                                   
    7B19  dec word ptr [0x45cc]                       
    7B1D  jmp L_7C0D                                  
L_7B20:
    7B20  xor ax, ax                                  
    7B22  mov word ptr [0x45e2], ax                   
    7B25  mov word ptr [0x45e0], ax                   
    7B28  mov ax, word ptr [0x45ca]                   
    7B2B  jmp L_7BF8                                  
L_7B2E:
    7B2E  mov ax, word ptr [0x45c8]                   
    7B31  shl ax, 1                                   
    7B33  mov si, ax                                  
    7B35  mov word ptr [bp], ax                       
    7B38  mov ax, word ptr [si + 0x45e6]              
    7B3C  mov bx, 3                                   
    7B3F  imul bx                                     
    7B41  mov bx, word ptr [si + 0x45e4]              
    7B45  mov word ptr [0x45cc], ax                   
    7B48  sub ax, 3                                   
    7B4B  mov cx, word ptr [0x45c8]                   
    7B4F  inc cx                                      
    7B50  inc cx                                      
    7B51  mov word ptr [0x45c8], cx                   
    7B55  shl cx, 1                                   
    7B57  mov si, cx                                  
    7B59  cmp word ptr [si + 0x45e4], 0x7d64          
    7B5F  mov word ptr [0x45dc], ax                   
    7B62  mov word ptr [0x45ce], bx                   
    7B66  je L_7B6B                                   
    7B68  jmp L_7C0D                                  
L_7B6B:
    7B6B  mov word ptr [0x45c8], 0                    
    7B71  jmp L_7C0D                                  
L_7B74:
    7B74  mov ax, word ptr [0x45c8]                   
    7B77  shl ax, 1                                   
    7B79  mov si, ax                                  
    7B7B  mov word ptr [bp], ax                       
    7B7E  mov ax, word ptr [si + 0x4868]              
    7B82  mov bx, 6                                   
    7B85  imul bx                                     
    7B87  mov bx, word ptr [si + 0x4866]              
    7B8B  mov word ptr [0x45dc], 0xc                  
    7B91  mov cx, word ptr [0x45c8]                   
    7B95  inc cx                                      
    7B96  inc cx                                      
    7B97  mov word ptr [0x45c8], cx                   
    7B9B  shl cx, 1                                   
    7B9D  mov si, cx                                  
    7B9F  cmp word ptr [si + 0x4866], 0x7d64          
    7BA5  mov word ptr [0x45cc], ax                   
    7BA8  mov word ptr [0x45ce], bx                   
    7BAC  jne L_7C0D                                  
    7BAE  mov word ptr [0x45c8], 0                    
    7BB4  jmp L_7C0D                                  
L_7BB6:
    7BB6  mov ax, word ptr [0x45c8]                   
    7BB9  shl ax, 1                                   
    7BBB  mov si, ax                                  
    7BBD  mov word ptr [bp], ax                       
    7BC0  mov ax, word ptr [si + 0x4aae]              
    7BC4  mov bx, 0xa                                 
    7BC7  imul bx                                     
    7BC9  mov bx, word ptr [si + 0x4aac]              
    7BCD  mov word ptr [0x45cc], ax                   
    7BD0  sub ax, 0xa                                 
    7BD3  mov cx, word ptr [0x45c8]                   
    7BD7  inc cx                                      
    7BD8  inc cx                                      
    7BD9  mov word ptr [0x45c8], cx                   
    7BDD  shl cx, 1                                   
    7BDF  mov si, cx                                  
    7BE1  cmp word ptr [si + 0x4aac], 0x7d64          
    7BE7  mov word ptr [0x45dc], ax                   
    7BEA  mov word ptr [0x45ce], bx                   
    7BEE  jne L_7C0D                                  
    7BF0  mov word ptr [0x45c8], 0                    
    7BF6  jmp L_7C0D                                  
L_7BF8:
    7BF8  cmp ax, 2                                   
    7BFB  je L_7BB6                                   
    7BFD  cmp ax, 1                                   
    7C00  jne L_7C05                                  
    7C02  jmp L_7B74                                  
L_7C05:
    7C05  cmp ax, 0                                   
    7C08  jne L_7C0D                                  
    7C0A  jmp L_7B2E                                  
L_7C0D:
    7C0D  mov ax, word ptr [0x45e2]                   
    7C10  inc ax                                      
    7C11  mov word ptr [0x456c], 1                    
    7C17  mov bx, word ptr [0x45ce]                   
    7C1B  cmp ax, word ptr [0x45dc]                   
    7C1F  mov word ptr [0x45e2], ax                   
    7C22  mov word ptr [0x4570], bx                   
    7C26  jl L_7C2E                                   
    7C28  mov word ptr [0x45e0], 2                    
L_7C2E:
    7C2E  mov ax, word ptr [0x45e0]                   
    7C31  jmp L_7C92                                  
L_7C33:
    7C33  mov ax, word ptr [0x4572]                   
    7C36  add ax, word ptr [0x45d6]                   
    7C3A  mov bx, word ptr [0x45d4]                   
    7C3E  cmp ax, bx                                  
    7C40  jl L_7C4E                                   
    7C42  mov word ptr [0x45e0], 1                    
    7C48  mov word ptr [0x4572], bx                   
    7C4C  jmp L_7CA1                                  
L_7C4E:
    7C4E  mov ax, word ptr [0x45d6]                   
    7C51  add word ptr [0x4572], ax                   
    7C55  jmp L_7CA1                                  
L_7C57:
    7C57  mov ax, word ptr [0x4572]                   
    7C5A  sub ax, word ptr [0x45da]                   
    7C5E  mov bx, word ptr [0x45d8]                   
    7C62  cmp ax, bx                                  
    7C64  jg L_7C6C                                   
    7C66  mov word ptr [0x4572], bx                   
    7C6A  jmp L_7CA1                                  
L_7C6C:
    7C6C  mov ax, word ptr [0x45da]                   
    7C6F  sub word ptr [0x4572], ax                   
    7C73  jmp L_7CA1                                  
L_7C75:
    7C75  mov ax, word ptr [0x4572]                   
    7C78  sub ax, word ptr [0x45de]                   
    7C7C  cmp ax, 1                                   
    7C7F  jg L_7C89                                   
    7C81  mov word ptr [0x4572], 1                    
    7C87  jmp L_7CA1                                  
L_7C89:
    7C89  mov ax, word ptr [0x45de]                   
    7C8C  sub word ptr [0x4572], ax                   
    7C90  jmp L_7CA1                                  
L_7C92:
    7C92  cmp ax, 2                                   
    7C95  je L_7C75                                   
    7C97  cmp ax, 1                                   
    7C9A  je L_7C57                                   
    7C9C  cmp ax, 0                                   
    7C9F  je L_7C33                                   
L_7CA1:
    7CA1  cmp word ptr [0x4572], 1                    
    7CA6  jne L_7CAE                                  
    7CA8  mov word ptr [0x4570], 0x7d00               
L_7CAE:
    7CAE  add sp, 4                                   
    7CB1  pop bp                                      
    7CB2  ret                                         

;----------------------------------------------------------------------------
sub_7CB3:
    7CB3  push bp                                     
    7CB4  mov bp, sp                                  
    7CB6  mov word ptr [0x45d2], 1                    
    7CBC  pop bp                                      
    7CBD  ret                                         

;----------------------------------------------------------------------------
sub_7CBE:
    7CBE  push bp                                     
    7CBF  mov bp, sp                                  
    7CC1  mov word ptr [0x45d2], 0                    
    7CC7  pop bp                                      
    7CC8  ret                                         

;----------------------------------------------------------------------------
sub_7CC9:
    7CC9  push bp                                     
    7CCA  sub sp, 4                                   
    7CCD  mov bp, sp                                  
    7CCF  mov ax, 0x61                                
    7CD2  push ax                                     
    7CD3  call sub_8DDD                               
    7CD6  mov sp, bp                                  
    7CD8  mov word ptr [bp + 2], ax                   
    7CDB  and ax, 0xfc                                
    7CDE  and ax, 0xfffd                              
    7CE1  and ax, 0xfffe                              
    7CE4  push ax                                     
    7CE5  mov bx, 0x61                                
    7CE8  push bx                                     
    7CE9  mov word ptr [bp + 2], ax                   
    7CEC  call sub_8DE8                               
    7CEF  mov sp, bp                                  
    7CF1  mov ax, 0xff                                
    7CF4  push ax                                     
    7CF5  mov ax, 0x40                                
    7CF8  push ax                                     
    7CF9  call sub_8DE8                               
    7CFC  mov sp, bp                                  
    7CFE  mov ax, 0xff                                
    7D01  push ax                                     
    7D02  mov ax, 0x40                                
    7D05  push ax                                     
    7D06  call sub_8DE8                               
    7D09  mov sp, bp                                  
    7D0B  add sp, 4                                   
    7D0E  pop bp                                      
    7D0F  ret                                         

;----------------------------------------------------------------------------
sub_7D10:
    7D10  push bp                                     
    7D11  sub sp, 4                                   
    7D14  mov bp, sp                                  
    7D16  mov ax, 0xb6                                
    7D19  push ax                                     
    7D1A  mov ax, 0x43                                
    7D1D  push ax                                     
    7D1E  call sub_8DE8                               
    7D21  mov sp, bp                                  
    7D23  mov ax, 0x20                                
    7D26  push ax                                     
    7D27  mov ax, 0x42                                
    7D2A  push ax                                     
    7D2B  call sub_8DE8                               
    7D2E  mov sp, bp                                  
    7D30  xor ax, ax                                  
    7D32  push ax                                     
    7D33  mov ax, 0x42                                
    7D36  push ax                                     
    7D37  call sub_8DE8                               
    7D3A  mov sp, bp                                  
    7D3C  mov ax, 0x61                                
    7D3F  push ax                                     
    7D40  call sub_8DDD                               
    7D43  mov sp, bp                                  
    7D45  mov word ptr [bp + 2], ax                   
    7D48  and ax, 0xfc                                
    7D4B  or ax, 2                                    
    7D4E  or ax, 1                                    
    7D51  push ax                                     
    7D52  mov bx, 0x61                                
    7D55  push bx                                     
    7D56  mov word ptr [bp + 2], ax                   
    7D59  call sub_8DE8                               
    7D5C  mov sp, bp                                  
    7D5E  mov ax, 0x36                                
    7D61  push ax                                     
    7D62  mov ax, 0x43                                
    7D65  push ax                                     
    7D66  call sub_8DE8                               
    7D69  mov sp, bp                                  
    7D6B  xor ax, ax                                  
    7D6D  push ax                                     
    7D6E  mov ax, 0x40                                
    7D71  push ax                                     
    7D72  call sub_8DE8                               
    7D75  mov sp, bp                                  
    7D77  mov ax, 0x80                                
    7D7A  push ax                                     
    7D7B  mov ax, 0x40                                
    7D7E  push ax                                     
    7D7F  call sub_8DE8                               
    7D82  mov sp, bp                                  
    7D84  mov ax, 1                                   
    7D87  xor bx, bx                                  
    7D89  mov word ptr [0x456c], 2                    
    7D8F  mov word ptr [0x4570], 0x2ee0               
    7D95  mov word ptr [0x4572], 8                    
    7D9B  mov word ptr [0x456e], 0x28                 
    7DA1  mov word ptr [0x456a], ax                   
    7DA4  mov word ptr [0x4566], ax                   
    7DA7  mov word ptr [0x248], bx                    
    7DAB  mov word ptr [0x4568], bx                   
    7DAF  call sub_7E7C                               
    7DB2  call sub_72D7                               
    7DB5  call sub_7EFF                               
    7DB8  mov word ptr [0x24a], 0xffff                
    7DBE  xor ax, ax                                  
    7DC0  push ax                                     
    7DC1  mov ax, 0x40                                
    7DC4  push ax                                     
    7DC5  call sub_8DE8                               
    7DC8  mov sp, bp                                  
    7DCA  mov ax, 0x40                                
    7DCD  push ax                                     
    7DCE  push ax                                     
    7DCF  call sub_8DE8                               
    7DD2  mov sp, bp                                  
    7DD4  add sp, 4                                   
    7DD7  pop bp                                      
    7DD8  ret                                         

;----------------------------------------------------------------------------
sub_7DD9:
    7DD9  push bp                                     
    7DDA  sub sp, 4                                   
    7DDD  mov bp, sp                                  
    7DDF  cmp word ptr [0x4566], 0                    
    7DE4  jne L_7DE9                                  
    7DE6  jmp L_7E77                                  
L_7DE9:
    7DE9  push word ptr [0x456e]                      
    7DED  call sub_7FD5                               
    7DF0  mov sp, bp                                  
    7DF2  cmp word ptr [0x4570], 0x3e8                
    7DF8  jge L_7E07                                  
    7DFA  cmp word ptr [0x456c], 2                    
    7DFF  jne L_7E07                                  
    7E01  mov word ptr [0x4570], 0x3e8                
L_7E07:
    7E07  cmp word ptr [0x4570], 0x3e8                
    7E0D  jge L_7E1C                                  
    7E0F  cmp word ptr [0x456c], 1                    
    7E14  jne L_7E1C                                  
    7E16  mov word ptr [0x4570], 0x3e8                
L_7E1C:
    7E1C  mov ax, word ptr [0x4570]                   
    7E1F  and ax, 0xff                                
    7E22  push ax                                     
    7E23  mov ax, 0x40                                
    7E26  push ax                                     
    7E27  call sub_8DE8                               
    7E2A  mov sp, bp                                  
    7E2C  mov cl, 8                                   
    7E2E  mov ax, word ptr [0x4570]                   
    7E31  sar ax, cl                                  
    7E33  push ax                                     
    7E34  mov ax, 0x40                                
    7E37  push ax                                     
    7E38  call sub_8DE8                               
    7E3B  mov sp, bp                                  
    7E3D  mov ax, word ptr [0x4570]                   
    7E40  cmp ax, 0x3e80                              
    7E43  jge L_7E4E                                  
    7E45  shl ax, 1                                   
    7E47  shl ax, 1                                   
    7E49  mov word ptr [0x24a], ax                    
    7E4C  jmp L_7E54                                  
L_7E4E:
    7E4E  mov word ptr [0x24a], 0xffff                
L_7E54:
    7E54  cmp word ptr [0x4572], 1                    
    7E59  jge L_7E61                                  
    7E5B  mov word ptr [0x4572], 1                    
L_7E61:
    7E61  cmp word ptr [0x4572], 0x32                 
    7E66  jle L_7E6E                                  
    7E68  mov word ptr [0x4572], 0x32                 
L_7E6E:
    7E6E  mov ax, word ptr [0x4572]                   
    7E71  mov word ptr [0x24f], ax                    
    7E74  call sub_7EB8                               
L_7E77:
    7E77  add sp, 4                                   
    7E7A  pop bp                                      
    7E7B  ret                                         

;----------------------------------------------------------------------------
sub_7E7C:
    7E7C  push bp                                     
    7E7D  sub sp, 4                                   
    7E80  mov bp, sp                                  
    7E82  cmp word ptr [0x456a], 1                    
    7E87  jne L_7EB3                                  
    7E89  xor ax, ax                                  
    7E8B  mov bx, 0x61                                
    7E8E  push bx                                     
    7E8F  mov word ptr [0x248], ax                    
    7E92  mov word ptr [0x456a], ax                   
    7E95  call sub_8DDD                               
    7E98  mov sp, bp                                  
    7E9A  mov word ptr [bp + 2], ax                   
    7E9D  and ax, 0xfc                                
    7EA0  or ax, 2                                    
    7EA3  or ax, 1                                    
    7EA6  push ax                                     
    7EA7  mov bx, 0x61                                
    7EAA  push bx                                     
    7EAB  mov word ptr [bp + 2], ax                   
    7EAE  call sub_8DE8                               
    7EB1  mov sp, bp                                  
L_7EB3:
    7EB3  add sp, 4                                   
    7EB6  pop bp                                      
    7EB7  ret                                         

;----------------------------------------------------------------------------
sub_7EB8:
    7EB8  push bp                                     
    7EB9  sub sp, 4                                   
    7EBC  mov bp, sp                                  
    7EBE  mov ax, word ptr [0x456c]                   
    7EC1  cmp word ptr [0x456a], 0                    
    7EC6  mov word ptr [0x248], ax                    
    7EC9  jne L_7EFA                                  
    7ECB  cmp word ptr [0x4566], 0                    
    7ED0  je L_7EFA                                   
    7ED2  mov word ptr [0x456a], 1                    
    7ED8  mov ax, 0x61                                
    7EDB  push ax                                     
    7EDC  call sub_8DDD                               
    7EDF  mov sp, bp                                  
    7EE1  mov word ptr [bp + 2], ax                   
    7EE4  and ax, 0xfc                                
    7EE7  or ax, 2                                    
    7EEA  or ax, 1                                    
    7EED  push ax                                     
    7EEE  mov bx, 0x61                                
    7EF1  push bx                                     
    7EF2  mov word ptr [bp + 2], ax                   
    7EF5  call sub_8DE8                               
    7EF8  mov sp, bp                                  
L_7EFA:
    7EFA  add sp, 4                                   
    7EFD  pop bp                                      
    7EFE  ret                                         

;----------------------------------------------------------------------------
sub_7EFF:
    7EFF  push bp                                     
    7F00  sub sp, 2                                   
    7F03  mov bp, sp                                  
    7F05  cmp word ptr [0x4568], 0                    
    7F0A  jne L_7F31                                  
    7F0C  call sub_0339                               
    7F0F  mov word ptr [0x24a], 0xffff                
    7F15  xor ax, ax                                  
    7F17  push ax                                     
    7F18  mov ax, 0x40                                
    7F1B  push ax                                     
    7F1C  call sub_8DE8                               
    7F1F  mov sp, bp                                  
    7F21  mov ax, 0x40                                
    7F24  push ax                                     
    7F25  push ax                                     
    7F26  call sub_8DE8                               
    7F29  mov sp, bp                                  
    7F2B  mov word ptr [0x4568], 1                    
L_7F31:
    7F31  add sp, 2                                   
    7F34  pop bp                                      
    7F35  ret                                         

;----------------------------------------------------------------------------
sub_7F36:
    7F36  push bp                                     
    7F37  sub sp, 4                                   
    7F3A  mov bp, sp                                  
    7F3C  cmp word ptr [0x4568], 0                    
    7F41  je L_7F4C                                   
    7F43  call sub_0374                               
    7F46  mov word ptr [0x4568], 0                    
L_7F4C:
    7F4C  mov ax, 0x28                                
    7F4F  push ax                                     
    7F50  call sub_7FA2                               
    7F53  mov sp, bp                                  
    7F55  mov ax, 0x61                                
    7F58  push ax                                     
    7F59  call sub_8DDD                               
    7F5C  mov sp, bp                                  
    7F5E  mov word ptr [bp + 2], ax                   
    7F61  and ax, 0xfc                                
    7F64  or ax, 2                                    
    7F67  or ax, 1                                    
    7F6A  push ax                                     
    7F6B  mov bx, 0x61                                
    7F6E  push bx                                     
    7F6F  mov word ptr [bp + 2], ax                   
    7F72  call sub_8DE8                               
    7F75  mov sp, bp                                  
    7F77  mov ax, 0x36                                
    7F7A  push ax                                     
    7F7B  mov ax, 0x43                                
    7F7E  push ax                                     
    7F7F  call sub_8DE8                               
    7F82  mov sp, bp                                  
    7F84  xor ax, ax                                  
    7F86  push ax                                     
    7F87  mov ax, 0x40                                
    7F8A  push ax                                     
    7F8B  call sub_8DE8                               
    7F8E  mov sp, bp                                  
    7F90  mov ax, 0x80                                
    7F93  push ax                                     
    7F94  mov ax, 0x40                                
    7F97  push ax                                     
    7F98  call sub_8DE8                               
    7F9B  mov sp, bp                                  
    7F9D  add sp, 4                                   
    7FA0  pop bp                                      
    7FA1  ret                                         

;----------------------------------------------------------------------------
sub_7FA2:
    7FA2  push bp                                     
    7FA3  sub sp, 2                                   
    7FA6  mov bp, sp                                  
    7FA8  cmp word ptr [0x4566], 0                    
    7FAD  je L_7FD0                                   
    7FAF  mov ax, word ptr [bp + 6]                   
    7FB2  and ax, 0xff                                
    7FB5  push ax                                     
    7FB6  mov ax, 0x42                                
    7FB9  push ax                                     
    7FBA  call sub_8DE8                               
    7FBD  mov sp, bp                                  
    7FBF  mov cl, 8                                   
    7FC1  mov ax, word ptr [bp + 6]                   
    7FC4  sar ax, cl                                  
    7FC6  push ax                                     
    7FC7  mov ax, 0x42                                
    7FCA  push ax                                     
    7FCB  call sub_8DE8                               
    7FCE  mov sp, bp                                  
L_7FD0:
    7FD0  add sp, 2                                   
    7FD3  pop bp                                      
    7FD4  ret                                         

;----------------------------------------------------------------------------
sub_7FD5:
    7FD5  push bp                                     
    7FD6  sub sp, 2                                   
    7FD9  mov bp, sp                                  
    7FDB  mov ax, word ptr [bp + 6]                   
    7FDE  and ax, 0xff                                
    7FE1  push ax                                     
    7FE2  mov ax, 0x42                                
    7FE5  push ax                                     
    7FE6  call sub_8DE8                               
    7FE9  mov sp, bp                                  
    7FEB  mov cl, 8                                   
    7FED  mov ax, word ptr [bp + 6]                   
    7FF0  sar ax, cl                                  
    7FF2  push ax                                     
    7FF3  mov ax, 0x42                                
    7FF6  push ax                                     
    7FF7  call sub_8DE8                               
    7FFA  mov sp, bp                                  
    7FFC  add sp, 2                                   
    7FFF  pop bp                                      
    8000  ret                                         

;----------------------------------------------------------------------------
sub_8001:
    8001  push bp                                     
    8002  sub sp, 2                                   
    8005  mov bp, sp                                  
    8007  mov ax, word ptr [bp + 0xa]                 
    800A  jmp L_80DD                                  
L_800D:
    800D  mov ax, word ptr [bp + 8]                   
    8010  mov bx, 0xf                                 
    8013  imul bx                                     
    8015  mov bx, ax                                  
    8017  add bx, word ptr [bp + 6]                   
    801A  mov al, byte ptr [bx + 0x4b0e]              
    801E  xor ah, ah                                  
    8020  add sp, 2                                   
    8023  pop bp                                      
    8024  ret                                         
L_8025:
    8025  mov ax, word ptr [bp + 8]                   
    8028  mov bx, 0xf                                 
    802B  imul bx                                     
    802D  mov bx, ax                                  
    802F  add bx, word ptr [bp + 6]                   
    8032  mov al, byte ptr [bx + 0x4ba4]              
    8036  xor ah, ah                                  
    8038  add sp, 2                                   
    803B  pop bp                                      
    803C  ret                                         
L_803D:
    803D  mov ax, word ptr [bp + 8]                   
    8040  mov bx, 0xf                                 
    8043  imul bx                                     
    8045  mov bx, ax                                  
    8047  add bx, word ptr [bp + 6]                   
    804A  mov al, byte ptr [bx + 0x4c3a]              
    804E  xor ah, ah                                  
    8050  add sp, 2                                   
    8053  pop bp                                      
    8054  ret                                         
L_8055:
    8055  mov ax, word ptr [bp + 8]                   
    8058  mov bx, 0xf                                 
    805B  imul bx                                     
    805D  mov bx, ax                                  
    805F  add bx, word ptr [bp + 6]                   
    8062  mov al, byte ptr [bx + 0x4cd0]              
    8066  xor ah, ah                                  
    8068  add sp, 2                                   
    806B  pop bp                                      
    806C  ret                                         
L_806D:
    806D  mov ax, word ptr [bp + 8]                   
    8070  mov bx, 0xf                                 
    8073  imul bx                                     
    8075  mov bx, ax                                  
    8077  add bx, word ptr [bp + 6]                   
    807A  mov al, byte ptr [bx + 0x4d66]              
    807E  xor ah, ah                                  
    8080  add sp, 2                                   
    8083  pop bp                                      
    8084  ret                                         
L_8085:
    8085  mov ax, word ptr [bp + 8]                   
    8088  mov bx, 0xf                                 
    808B  imul bx                                     
    808D  mov bx, ax                                  
    808F  add bx, word ptr [bp + 6]                   
    8092  mov al, byte ptr [bx + 0x4dfc]              
    8096  xor ah, ah                                  
    8098  add sp, 2                                   
    809B  pop bp                                      
    809C  ret                                         
L_809D:
    809D  mov ax, word ptr [bp + 8]                   
    80A0  mov bx, 0xf                                 
    80A3  imul bx                                     
    80A5  mov bx, ax                                  
    80A7  add bx, word ptr [bp + 6]                   
    80AA  mov al, byte ptr [bx + 0x4e92]              
    80AE  xor ah, ah                                  
    80B0  add sp, 2                                   
    80B3  pop bp                                      
    80B4  ret                                         
L_80B5:
    80B5  mov ax, word ptr [bp + 8]                   
    80B8  mov bx, 0xf                                 
    80BB  imul bx                                     
    80BD  mov bx, ax                                  
    80BF  add bx, word ptr [bp + 6]                   
    80C2  mov al, byte ptr [bx + 0x4f28]              
    80C6  xor ah, ah                                  
    80C8  add sp, 2                                   
    80CB  pop bp                                      
    80CC  ret                                         
          ; jump table (switch at 80EB, values 1..8, default L_80F0)
          ;   case 1 -> L_800D
          ;   case 2 -> L_8025
          ;   case 3 -> L_803D
          ;   case 4 -> L_8055
          ;   case 5 -> L_806D
          ;   case 6 -> L_8085
          ;   case 7 -> L_809D
          ;   case 8 -> L_80B5
L_80DD:
    80DD  mov si, ax                                  
    80DF  sub si, 1                                   
    80E2  jb L_80F0                                   
    80E4  cmp si, 8                                   
    80E7  jae L_80F0                                  
    80E9  shl si, 1                                   
    80EB  jmp word ptr cs:[si - 0x7f33]               
L_80F0:
    80F0  add sp, 2                                   
    80F3  pop bp                                      
    80F4  ret                                         

;----------------------------------------------------------------------------
sub_80F5:
    80F5  push bp                                     
    80F6  mov bp, sp                                  
    80F8  mov ax, word ptr [bp + 4]                   
    80FB  jmp L_8140                                  
L_80FD:
    80FD  mov ax, 1                                   
    8100  pop bp                                      
    8101  ret                                         
L_8102:
    8102  mov ax, 2                                   
    8105  pop bp                                      
    8106  ret                                         
L_8107:
    8107  mov ax, 3                                   
    810A  pop bp                                      
    810B  ret                                         
L_810C:
    810C  mov ax, 4                                   
    810F  pop bp                                      
    8110  ret                                         
L_8111:
    8111  mov ax, 5                                   
    8114  pop bp                                      
    8115  ret                                         
L_8116:
    8116  mov ax, 6                                   
    8119  pop bp                                      
    811A  ret                                         
L_811B:
    811B  mov ax, 7                                   
    811E  pop bp                                      
    811F  ret                                         
L_8120:
    8120  mov ax, 8                                   
    8123  pop bp                                      
    8124  ret                                         
L_8125:
    8125  mov ax, 9                                   
    8128  pop bp                                      
    8129  ret                                         
L_812A:
    812A  xor ax, ax                                  
    812C  pop bp                                      
    812D  ret                                         
          ; jump table (switch at 814E, values 49..57, default L_8153)
          ;   case 49 -> L_80FD
          ;   case 50 -> L_8102
          ;   case 51 -> L_8107
          ;   case 52 -> L_810C
          ;   case 53 -> L_8111
          ;   case 54 -> L_8116
          ;   case 55 -> L_811B
          ;   case 56 -> L_8120
          ;   case 57 -> L_8125
L_8140:
    8140  mov si, ax                                  
    8142  sub si, 0x31                                
    8145  jb L_8153                                   
    8147  cmp si, 9                                   
    814A  jae L_8153                                  
    814C  shl si, 1                                   
    814E  jmp word ptr cs:[si - 0x7ed2]               
L_8153:
    8153  jmp L_812A                                  

;----------------------------------------------------------------------------
sub_8155:
    8155  push bp                                     
    8156  mov bp, sp                                  
    8158  mov ax, word ptr [bp + 4]                   
    815B  jmp L_8290                                  
L_815E:
    815E  mov ax, 0x41                                
    8161  pop bp                                      
    8162  ret                                         
L_8163:
    8163  mov ax, 0x42                                
    8166  pop bp                                      
    8167  ret                                         
L_8168:
    8168  mov ax, 0x43                                
    816B  pop bp                                      
    816C  ret                                         
L_816D:
    816D  mov ax, 0x44                                
    8170  pop bp                                      
    8171  ret                                         
L_8172:
    8172  mov ax, 0x45                                
    8175  pop bp                                      
    8176  ret                                         
L_8177:
    8177  mov ax, 0x46                                
    817A  pop bp                                      
    817B  ret                                         
L_817C:
    817C  mov ax, 0x47                                
    817F  pop bp                                      
    8180  ret                                         
L_8181:
    8181  mov ax, 0x48                                
    8184  pop bp                                      
    8185  ret                                         
L_8186:
    8186  mov ax, 0x49                                
    8189  pop bp                                      
    818A  ret                                         
L_818B:
    818B  mov ax, 0x4a                                
    818E  pop bp                                      
    818F  ret                                         
L_8190:
    8190  mov ax, 0x4b                                
    8193  pop bp                                      
    8194  ret                                         
L_8195:
    8195  mov ax, 0x4c                                
    8198  pop bp                                      
    8199  ret                                         
L_819A:
    819A  mov ax, 0x4d                                
    819D  pop bp                                      
    819E  ret                                         
L_819F:
    819F  mov ax, 0x4e                                
    81A2  pop bp                                      
    81A3  ret                                         
L_81A4:
    81A4  mov ax, 0x4f                                
    81A7  pop bp                                      
    81A8  ret                                         
L_81A9:
    81A9  mov ax, 0x50                                
    81AC  pop bp                                      
    81AD  ret                                         
L_81AE:
    81AE  mov ax, 0x51                                
    81B1  pop bp                                      
    81B2  ret                                         
L_81B3:
    81B3  mov ax, 0x52                                
    81B6  pop bp                                      
    81B7  ret                                         
L_81B8:
    81B8  mov ax, 0x53                                
    81BB  pop bp                                      
    81BC  ret                                         
L_81BD:
    81BD  mov ax, 0x54                                
    81C0  pop bp                                      
    81C1  ret                                         
L_81C2:
    81C2  mov ax, 0x55                                
    81C5  pop bp                                      
    81C6  ret                                         
L_81C7:
    81C7  mov ax, 0x56                                
    81CA  pop bp                                      
    81CB  ret                                         
L_81CC:
    81CC  mov ax, 0x57                                
    81CF  pop bp                                      
    81D0  ret                                         
L_81D1:
    81D1  mov ax, 0x58                                
    81D4  pop bp                                      
    81D5  ret                                         
L_81D6:
    81D6  mov ax, 0x59                                
    81D9  pop bp                                      
    81DA  ret                                         
L_81DB:
    81DB  mov ax, 0x5a                                
    81DE  pop bp                                      
    81DF  ret                                         
L_81E0:
    81E0  mov ax, 0x2e                                
    81E3  pop bp                                      
    81E4  ret                                         
L_81E5:
    81E5  mov ax, 0x20                                
    81E8  pop bp                                      
    81E9  ret                                         
L_81EA:
    81EA  mov ax, 0x30                                
    81ED  pop bp                                      
    81EE  ret                                         
L_81EF:
    81EF  mov ax, 0x31                                
    81F2  pop bp                                      
    81F3  ret                                         
L_81F4:
    81F4  mov ax, 0x32                                
    81F7  pop bp                                      
    81F8  ret                                         
L_81F9:
    81F9  mov ax, 0x33                                
    81FC  pop bp                                      
    81FD  ret                                         
L_81FE:
    81FE  mov ax, 0x34                                
    8201  pop bp                                      
    8202  ret                                         
L_8203:
    8203  mov ax, 0x35                                
    8206  pop bp                                      
    8207  ret                                         
L_8208:
    8208  mov ax, 0x36                                
    820B  pop bp                                      
    820C  ret                                         
L_820D:
    820D  mov ax, 0x37                                
    8210  pop bp                                      
    8211  ret                                         
L_8212:
    8212  mov ax, 0x38                                
    8215  pop bp                                      
    8216  ret                                         
L_8217:
    8217  mov ax, 0x39                                
    821A  pop bp                                      
    821B  ret                                         
L_821C:
    821C  xor ax, ax                                  
    821E  pop bp                                      
    821F  ret                                         
          ; jump table (switch at 829E, values 2..57, default L_82A3)
          ;   case 2 -> L_81EF
          ;   case 3 -> L_81F4
          ;   case 4 -> L_81F9
          ;   case 5 -> L_81FE
          ;   case 6 -> L_8203
          ;   case 7 -> L_8208
          ;   case 8 -> L_820D
          ;   case 9 -> L_8212
          ;   case 10 -> L_8217
          ;   case 11 -> L_81EA
          ;   case 12 -> L_82A3
          ;   case 13 -> L_82A3
          ;   case 14 -> L_82A3
          ;   case 15 -> L_82A3
          ;   case 16 -> L_81AE
          ;   case 17 -> L_81CC
          ;   case 18 -> L_8172
          ;   case 19 -> L_81B3
          ;   case 20 -> L_81BD
          ;   case 21 -> L_81D6
          ;   case 22 -> L_81C2
          ;   case 23 -> L_8186
          ;   case 24 -> L_81A4
          ;   case 25 -> L_81A9
          ;   case 26 -> L_82A3
          ;   case 27 -> L_82A3
          ;   case 28 -> L_82A3
          ;   case 29 -> L_82A3
          ;   case 30 -> L_815E
          ;   case 31 -> L_81B8
          ;   case 32 -> L_816D
          ;   case 33 -> L_8177
          ;   case 34 -> L_817C
          ;   case 35 -> L_8181
          ;   case 36 -> L_818B
          ;   case 37 -> L_8190
          ;   case 38 -> L_8195
          ;   case 39 -> L_82A3
          ;   case 40 -> L_82A3
          ;   case 41 -> L_82A3
          ;   case 42 -> L_82A3
          ;   case 43 -> L_82A3
          ;   case 44 -> L_81DB
          ;   case 45 -> L_81D1
          ;   case 46 -> L_8168
          ;   case 47 -> L_81C7
          ;   case 48 -> L_8163
          ;   case 49 -> L_819F
          ;   case 50 -> L_819A
          ;   case 51 -> L_82A3
          ;   case 52 -> L_81E0
          ;   case 53 -> L_82A3
          ;   case 54 -> L_82A3
          ;   case 55 -> L_82A3
          ;   case 56 -> L_82A3
          ;   case 57 -> L_81E5
L_8290:
    8290  mov si, ax                                  
    8292  sub si, 2                                   
    8295  jb L_82A3                                   
    8297  cmp si, 0x38                                
    829A  jae L_82A3                                  
    829C  shl si, 1                                   
    829E  jmp word ptr cs:[si - 0x7de0]               
L_82A3:
    82A3  jmp L_821C                                  

;----------------------------------------------------------------------------
sub_82A6:
    82A6  push bp                                     
    82A7  sub sp, 0xc                                 
    82AA  mov bp, sp                                  
    82AC  xor ax, ax                                  
    82AE  push ax                                     
    82AF  call sub_0540                               
    82B2  mov sp, bp                                  
    82B4  call sub_03F4                               
    82B7  mov ax, 1                                   
    82BA  push ax                                     
    82BB  call sub_0540                               
    82BE  mov sp, bp                                  
    82C0  xor ax, ax                                  
    82C2  push ax                                     
    82C3  call sub_04E7                               
    82C6  mov sp, bp                                  
    82C8  xor ax, ax                                  
    82CA  push ax                                     
    82CB  call sub_0520                               
    82CE  mov sp, bp                                  
    82D0  call sub_0E06                               
    82D3  call sub_5B3F                               
    82D6  xor ax, ax                                  
    82D8  mov word ptr [bp + 8], ax                   
    82DB  mov word ptr [0x5016], ax                   
L_82DE:
    82DE  cmp word ptr [bp + 8], 0xa                  
    82E2  jge L_82F4                                  
    82E4  call sub_026C                               
    82E7  cmp ax, 0x45                                
    82EA  mov word ptr [0x5016], ax                   
    82ED  je L_82F4                                   
    82EF  inc word ptr [bp + 8]                       
    82F2  jmp L_82DE                                  
L_82F4:
    82F4  cmp word ptr [0x5016], 0x45                 
    82F9  je L_82FE                                   
    82FB  call sub_8BEE                               
L_82FE:
    82FE  call sub_5DED                               
    8301  call sub_7D10                               
    8304  mov word ptr [0x500e], 1                    
L_830A:
    830A  call sub_72D7                               
    830D  mov ax, 0x4fbe                              
    8310  push ax                                     
    8311  call sub_083C                               
    8314  mov sp, bp                                  
    8316  call sub_1826                               
    8319  call sub_5B3F                               
    831C  xor ax, ax                                  
    831E  push ax                                     
    831F  call sub_04AE                               
    8322  mov sp, bp                                  
    8324  call sub_0482                               
    8327  call sub_17EB                               
    832A  mov ax, 3                                   
    832D  push ax                                     
    832E  int 0x63                                    
    8330  push ax                                     
    8331  mov ax, 0x64                                
    8334  push ax                                     
    8335  mov ax, 0x5018                              ; "BABY DIGGER"
    8338  push ax                                     
    8339  call sub_11A4                               
    833C  mov sp, bp                                  
    833E  call sub_6407                               
    8341  call sub_646E                               
    8344  call sub_0498                               
    8347  xor ax, ax                                  
    8349  mov word ptr [bp + 4], ax                   
    834C  mov word ptr [0x665], ax                    
    834F  mov word ptr [bp + 6], ax                   
L_8352:
    8352  cmp word ptr [bp + 4], 0                    
    8356  je L_835B                                   
    8358  jmp L_8625                                  
L_835B:
    835B  call sub_5C5E                               
    835E  mov word ptr [bp + 4], ax                   
    8361  cmp word ptr [0x665], 0                     
    8366  je L_8379                                   
    8368  call sub_8984                               
    836B  call sub_6407                               
    836E  mov byte ptr [0x658], 0                     
    8373  mov word ptr [0x665], 0                     
L_8379:
    8379  cmp word ptr [bp + 6], 0                    
    837D  jne L_83A4                                  
    837F  mov word ptr [bp + 8], 0x36                 
L_8384:
    8384  cmp word ptr [bp + 8], 0xae                 
    8389  jge L_83A4                                  
    838B  xor ax, ax                                  
    838D  push ax                                     
    838E  push word ptr [bp + 8]                      
    8391  mov ax, 0xa4                                
    8394  push ax                                     
    8395  mov ax, 0x5024                              ; "            "
    8398  push ax                                     
    8399  call sub_11A4                               
    839C  mov sp, bp                                  
    839E  add word ptr [bp + 8], 0xc                  
    83A2  jmp L_8384                                  
L_83A4:
    83A4  cmp word ptr [bp + 6], 0x32                 
    83A8  jne L_83C0                                  
    83AA  mov ax, 0x3f                                
    83AD  push ax                                     
    83AE  mov ax, 0x124                               
    83B1  push ax                                     
    83B2  mov ax, 8                                   
    83B5  push ax                                     
    83B6  call sub_07B1                               
    83B9  mov sp, bp                                  
    83BB  mov word ptr [bp + 0xa], 0x124              
L_83C0:
    83C0  mov ax, word ptr [bp + 6]                   
    83C3  cmp ax, 0x32                                
    83C6  jle L_83E8                                  
    83C8  cmp ax, 0x4d                                
    83CB  jg L_83E8                                   
    83CD  sub word ptr [bp + 0xa], 4                  
    83D1  mov ax, 0x3f                                
    83D4  push ax                                     
    83D5  push word ptr [bp + 0xa]                    
    83D8  mov ax, 4                                   
    83DB  push ax                                     
    83DC  mov ax, 1                                   
    83DF  push ax                                     
    83E0  xor ax, ax                                  
    83E2  push ax                                     
    83E3  call sub_1B84                               
    83E6  mov sp, bp                                  
L_83E8:
    83E8  cmp word ptr [bp + 6], 0x4d                 
    83EC  jle L_8405                                  
    83EE  mov ax, 0x3f                                
    83F1  push ax                                     
    83F2  mov ax, 0xb8                                
    83F5  push ax                                     
    83F6  xor ax, ax                                  
    83F8  push ax                                     
    83F9  mov ax, 1                                   
    83FC  push ax                                     
    83FD  xor ax, ax                                  
    83FF  push ax                                     
    8400  call sub_1B84                               
    8403  mov sp, bp                                  
L_8405:
    8405  cmp word ptr [bp + 6], 0x53                 
    8409  jne L_8420                                  
    840B  mov ax, 2                                   
    840E  push ax                                     
    840F  mov ax, 0x40                                
    8412  push ax                                     
    8413  mov ax, 0xd8                                
    8416  push ax                                     
    8417  mov ax, 0x5031                              ; "NOBBIN"
    841A  push ax                                     
    841B  call sub_11A4                               
    841E  mov sp, bp                                  
L_8420:
    8420  cmp word ptr [bp + 6], 0x5a                 
    8424  jne L_8454                                  
    8426  mov ax, 0x52                                
    8429  push ax                                     
    842A  mov ax, 0x124                               
    842D  push ax                                     
    842E  mov ax, 9                                   
    8431  push ax                                     
    8432  call sub_07B1                               
    8435  mov sp, bp                                  
    8437  mov ax, 0x52                                
    843A  push ax                                     
    843B  mov ax, 0x124                               
    843E  push ax                                     
    843F  mov ax, 4                                   
    8442  push ax                                     
    8443  xor ax, ax                                  
    8445  push ax                                     
    8446  mov ax, 1                                   
    8449  push ax                                     
    844A  call sub_1B84                               
    844D  mov sp, bp                                  
    844F  mov word ptr [bp + 0xa], 0x124              
L_8454:
    8454  mov ax, word ptr [bp + 6]                   
    8457  cmp ax, 0x5a                                
    845A  jle L_847C                                  
    845C  cmp ax, 0x75                                
    845F  jg L_847C                                   
    8461  sub word ptr [bp + 0xa], 4                  
    8465  mov ax, 0x52                                
    8468  push ax                                     
    8469  push word ptr [bp + 0xa]                    
    846C  mov ax, 4                                   
    846F  push ax                                     
    8470  xor ax, ax                                  
    8472  push ax                                     
    8473  mov ax, 1                                   
    8476  push ax                                     
    8477  call sub_1B84                               
    847A  mov sp, bp                                  
L_847C:
    847C  cmp word ptr [bp + 6], 0x75                 
    8480  jle L_8497                                  
    8482  mov ax, 0x52                                
    8485  push ax                                     
    8486  mov ax, 0xb8                                
    8489  push ax                                     
    848A  xor ax, ax                                  
    848C  push ax                                     
    848D  push ax                                     
    848E  mov ax, 1                                   
    8491  push ax                                     
    8492  call sub_1B84                               
    8495  mov sp, bp                                  
L_8497:
    8497  cmp word ptr [bp + 6], 0x7b                 
    849B  jne L_84B2                                  
    849D  mov ax, 2                                   
    84A0  push ax                                     
    84A1  mov ax, 0x53                                
    84A4  push ax                                     
    84A5  mov ax, 0xd8                                
    84A8  push ax                                     
    84A9  mov ax, 0x5038                              ; "HOBBIN"
    84AC  push ax                                     
    84AD  call sub_11A4                               
    84B0  mov sp, bp                                  
L_84B2:
    84B2  cmp word ptr [bp + 6], 0x82                 
    84B7  jne L_84E3                                  
    84B9  mov ax, 0x65                                
    84BC  push ax                                     
    84BD  mov ax, 0x124                               
    84C0  push ax                                     
    84C1  xor ax, ax                                  
    84C3  push ax                                     
    84C4  call sub_07B1                               
    84C7  mov sp, bp                                  
    84C9  mov ax, 1                                   
    84CC  push ax                                     
    84CD  mov ax, 0x65                                
    84D0  push ax                                     
    84D1  mov ax, 0x124                               
    84D4  push ax                                     
    84D5  mov ax, 4                                   
    84D8  push ax                                     
    84D9  call sub_263F                               
    84DC  mov sp, bp                                  
    84DE  mov word ptr [bp + 0xa], 0x124              
L_84E3:
    84E3  mov ax, word ptr [bp + 6]                   
    84E6  cmp ax, 0x82                                
    84E9  jle L_8508                                  
    84EB  cmp ax, 0x9d                                
    84EE  jg L_8508                                   
    84F0  sub word ptr [bp + 0xa], 4                  
    84F4  mov ax, 1                                   
    84F7  push ax                                     
    84F8  mov ax, 0x65                                
    84FB  push ax                                     
    84FC  push word ptr [bp + 0xa]                    
    84FF  mov ax, 4                                   
    8502  push ax                                     
    8503  call sub_263F                               
    8506  mov sp, bp                                  
L_8508:
    8508  cmp word ptr [bp + 6], 0x9d                 
    850D  jle L_8523                                  
    850F  mov ax, 1                                   
    8512  push ax                                     
    8513  mov ax, 0x65                                
    8516  push ax                                     
    8517  mov ax, 0xb8                                
    851A  push ax                                     
    851B  xor ax, ax                                  
    851D  push ax                                     
    851E  call sub_263F                               
    8521  mov sp, bp                                  
L_8523:
    8523  cmp word ptr [bp + 6], 0xa3                 
    8528  jne L_853F                                  
    852A  mov ax, 2                                   
    852D  push ax                                     
    852E  mov ax, 0x66                                
    8531  push ax                                     
    8532  mov ax, 0xd8                                
    8535  push ax                                     
    8536  mov ax, 0x503f                              ; "DIGGER"
    8539  push ax                                     
    853A  call sub_11A4                               
    853D  mov sp, bp                                  
L_853F:
    853F  cmp word ptr [bp + 6], 0xb2                 
    8544  jne L_856B                                  
    8546  mov ax, 0x78                                
    8549  push ax                                     
    854A  mov ax, 0xb8                                
    854D  push ax                                     
    854E  mov ax, 1                                   
    8551  push ax                                     
    8552  call sub_07B1                               
    8555  mov sp, bp                                  
    8557  mov ax, 0x78                                
    855A  push ax                                     
    855B  mov ax, 0xb8                                
    855E  push ax                                     
    855F  xor ax, ax                                  
    8561  push ax                                     
    8562  mov ax, 1                                   
    8565  push ax                                     
    8566  call sub_1E9D                               
    8569  mov sp, bp                                  
L_856B:
    856B  cmp word ptr [bp + 6], 0xb7                 
    8570  jne L_8587                                  
    8572  mov ax, 2                                   
    8575  push ax                                     
    8576  mov ax, 0x79                                
    8579  push ax                                     
    857A  mov ax, 0xd8                                
    857D  push ax                                     
    857E  mov ax, 0x5046                              ; "GOLD"
    8581  push ax                                     
    8582  call sub_11A4                               
    8585  mov sp, bp                                  
L_8587:
    8587  cmp word ptr [bp + 6], 0xc6                 
    858C  jne L_859B                                  
    858E  mov ax, 0x8d                                
    8591  push ax                                     
    8592  mov ax, 0xb8                                
    8595  push ax                                     
    8596  call sub_208A                               
    8599  mov sp, bp                                  
L_859B:
    859B  cmp word ptr [bp + 6], 0xcb                 
    85A0  jne L_85B7                                  
    85A2  mov ax, 2                                   
    85A5  push ax                                     
    85A6  mov ax, 0x8c                                
    85A9  push ax                                     
    85AA  mov ax, 0xd8                                
    85AD  push ax                                     
    85AE  mov ax, 0x504b                              ; "EMERALD"
    85B1  push ax                                     
    85B2  call sub_11A4                               
    85B5  mov sp, bp                                  
L_85B7:
    85B7  cmp word ptr [bp + 6], 0xda                 
    85BC  jne L_85CB                                  
    85BE  mov ax, 0x9e                                
    85C1  push ax                                     
    85C2  mov ax, 0xb8                                
    85C5  push ax                                     
    85C6  call sub_260E                               
    85C9  mov sp, bp                                  
L_85CB:
    85CB  cmp word ptr [bp + 6], 0xdf                 
    85D0  jne L_85E7                                  
    85D2  mov ax, 2                                   
    85D5  push ax                                     
    85D6  mov ax, 0x9f                                
    85D9  push ax                                     
    85DA  mov ax, 0xd8                                
    85DD  push ax                                     
    85DE  mov ax, 0x5053                              ; "BONUS"
    85E1  push ax                                     
    85E2  call sub_11A4                               
    85E5  mov sp, bp                                  
L_85E7:
    85E7  mov ax, word ptr [bp + 6]                   
    85EA  inc ax                                      
    85EB  cmp ax, 0xfa                                
    85EE  mov word ptr [bp + 6], ax                   
    85F1  jle L_85F8                                  
    85F3  mov word ptr [bp + 6], 0                    
L_85F8:
    85F8  mov word ptr [bp + 8], 0                    
L_85FD:
    85FD  cmp word ptr [bp + 8], 0x2d                 
    8601  jl L_8606                                   
    8603  jmp L_8352                                  
L_8606:
    8606  mov ax, 1                                   
    8609  push ax                                     
    860A  call sub_023F                               
    860D  mov sp, bp                                  
    860F  mov al, byte ptr [0x658]                    
    8612  test al, al                                 
    8614  je L_8620                                   
    8616  xor ah, ah                                  
    8618  and ax, 0x80                                
    861B  jne L_8620                                  
    861D  jmp L_8352                                  
L_8620:
    8620  inc word ptr [bp + 8]                       
    8623  jmp L_85FD                                  
L_8625:
    8625  mov ax, 1                                   
    8628  mov bx, 3                                   
    862B  cmp word ptr [0x500e], 2                    
    8630  mov word ptr [0x4fe2], ax                   
    8633  mov word ptr [0x4fe0], bx                   
    8637  jne L_8642                                  
    8639  mov word ptr [0x4fea], ax                   
    863C  mov word ptr [0x4fe8], bx                   
    8640  jmp L_8648                                  
L_8642:
    8642  mov word ptr [0x4fe8], 0                    
L_8648:
    8648  xor ax, ax                                  
    864A  push ax                                     
    864B  call sub_04AE                               
    864E  mov sp, bp                                  
    8650  mov word ptr [0x500c], 0                    
    8656  call sub_89A4                               
    8659  mov word ptr [0x500c], 1                    
    865F  call sub_89A4                               
    8662  call sub_5EEA                               
    8665  mov ax, 1                                   
    8668  cmp word ptr [0x500e], 2                    
    866D  mov word ptr [0x5010], ax                   
    8670  jne L_8675                                  
    8672  mov word ptr [0x5012], ax                   
L_8675:
    8675  mov word ptr [0x500c], 0                    
L_867B:
    867B  cmp word ptr [0x4fe0], 0                    
    8680  jne L_868C                                  
    8682  cmp word ptr [0x4fe8], 0                    
    8687  jne L_868C                                  
    8689  jmp L_830A                                  
L_868C:
    868C  mov cl, 3                                   
    868E  mov ax, word ptr [0x500c]                   
    8691  shl ax, cl                                  
    8693  mov si, ax                                  
    8695  mov word ptr [si + 0x4fde], 0               
L_869B:
    869B  mov cl, 3                                   
    869D  mov ax, word ptr [0x500c]                   
    86A0  shl ax, cl                                  
    86A2  mov si, ax                                  
    86A4  cmp word ptr [si + 0x4fde], 0               
    86A9  mov word ptr [bp], ax                       
    86AC  jne L_86BD                                  
    86AE  cmp word ptr [si + 0x4fe0], 0               
    86B3  je L_86BD                                   
    86B5  call sub_1A03                               
    86B8  call sub_86F1                               
    86BB  jmp L_869B                                  
L_86BD:
    86BD  cmp word ptr [0x500c], 0                    
    86C2  jne L_86D9                                  
    86C4  cmp word ptr [0x4fe8], 0                    
    86C9  je L_867B                                   
    86CB  mov ax, 1                                   
    86CE  mov word ptr [0x500c], ax                   
    86D1  mov word ptr [0x5010], ax                   
    86D4  mov word ptr [0x5012], ax                   
    86D7  jmp L_867B                                  
L_86D9:
    86D9  cmp word ptr [0x4fe0], 0                    
    86DE  je L_867B                                   
    86E0  mov ax, 1                                   
    86E3  mov word ptr [0x500c], 0                    
    86E9  mov word ptr [0x5010], ax                   
    86EC  mov word ptr [0x5012], ax                   
    86EF  jmp L_867B                                  

;----------------------------------------------------------------------------
sub_86F1:
    86F1  push bp                                     
    86F2  sub sp, 6                                   
    86F5  mov bp, sp                                  
    86F7  cmp word ptr [0x5016], 0x45                 
    86FC  je L_8701                                   
    86FE  call sub_8BEE                               
L_8701:
    8701  cmp word ptr [0x5010], 0                    
    8706  jne L_870B                                  
    8708  jmp L_87E6                                  
L_870B:
    870B  mov word ptr [0x5010], 0                    
    8711  call sub_89CD                               
    8714  cmp word ptr [0x5012], 0                    
    8719  jne L_871E                                  
    871B  jmp L_87E9                                  
L_871E:
    871E  mov word ptr [0x5012], 0                    
    8724  mov ax, 0x5059                              ; "PLAYER "
    8727  push ax                                     
    8728  mov ax, 0x4fee                              
    872B  push ax                                     
    872C  call sub_8D2D                               
    872F  mov sp, bp                                  
    8731  cmp word ptr [0x500c], 0                    
    8736  jne L_8747                                  
    8738  mov ax, 0x5061                              
    873B  push ax                                     
    873C  mov ax, 0x4fee                              
    873F  push ax                                     
    8740  call sub_8DF4                               
    8743  mov sp, bp                                  
    8745  jmp L_8754                                  
L_8747:
    8747  mov ax, 0x5063                              
    874A  push ax                                     
    874B  mov ax, 0x4fee                              
    874E  push ax                                     
    874F  call sub_8DF4                               
    8752  mov sp, bp                                  
L_8754:
    8754  call sub_8A3B                               
    8757  mov word ptr [bp + 4], 0                    
L_875C:
    875C  cmp word ptr [bp + 4], 0xf                  
    8760  jge L_87D9                                  
    8762  mov ax, 1                                   
    8765  push ax                                     
    8766  xor ax, ax                                  
    8768  push ax                                     
    8769  mov ax, 0x6c                                
    876C  push ax                                     
    876D  mov ax, 0x4fee                              
    8770  push ax                                     
    8771  call sub_11A4                               
    8774  mov sp, bp                                  
    8776  mov ax, 1                                   
    8779  push ax                                     
    877A  call sub_5F2E                               
    877D  mov sp, bp                                  
    877F  mov ax, 0x14                                
    8782  push ax                                     
    8783  call sub_023F                               
    8786  mov sp, bp                                  
    8788  mov ax, 2                                   
    878B  push ax                                     
    878C  xor ax, ax                                  
    878E  push ax                                     
    878F  mov ax, 0x6c                                
    8792  push ax                                     
    8793  mov ax, 0x4fee                              
    8796  push ax                                     
    8797  call sub_11A4                               
    879A  mov sp, bp                                  
    879C  mov ax, 2                                   
    879F  push ax                                     
    87A0  call sub_5F2E                               
    87A3  mov sp, bp                                  
    87A5  mov ax, 0x14                                
    87A8  push ax                                     
    87A9  call sub_023F                               
    87AC  mov sp, bp                                  
    87AE  mov ax, 3                                   
    87B1  push ax                                     
    87B2  xor ax, ax                                  
    87B4  push ax                                     
    87B5  mov ax, 0x6c                                
    87B8  push ax                                     
    87B9  mov ax, 0x4fee                              
    87BC  push ax                                     
    87BD  call sub_11A4                               
    87C0  mov sp, bp                                  
    87C2  mov ax, 3                                   
    87C5  push ax                                     
    87C6  call sub_5F2E                               
    87C9  mov sp, bp                                  
    87CB  mov ax, 0x14                                
    87CE  push ax                                     
    87CF  call sub_023F                               
    87D2  mov sp, bp                                  
    87D4  inc word ptr [bp + 4]                       
    87D7  jmp L_875C                                  
L_87D9:
    87D9  call sub_62D0                               
    87DC  xor ax, ax                                  
    87DE  push ax                                     
    87DF  call sub_5FA1                               
    87E2  mov sp, bp                                  
    87E4  jmp L_87E9                                  
L_87E6:
    87E6  call sub_89E4                               
L_87E9:
    87E9  mov byte ptr [0x658], 0                     
    87EE  mov ax, 3                                   
    87F1  push ax                                     
    87F2  xor ax, ax                                  
    87F4  push ax                                     
    87F5  mov ax, 0x6c                                
    87F8  push ax                                     
    87F9  mov ax, 0x5065                              ; "        "
    87FC  push ax                                     
    87FD  call sub_11A4                               
    8800  mov sp, bp                                  
    8802  call sub_5DE0                               
    8805  call sub_6345                               
    8808  mov ax, 1                                   
    880B  push ax                                     
    880C  call sub_7A70                               
    880F  mov sp, bp                                  
    8811  call sub_5BB9                               
L_8814:
    8814  mov cl, 3                                   
    8816  mov ax, word ptr [0x500c]                   
    8819  shl ax, cl                                  
    881B  mov si, ax                                  
    881D  cmp word ptr [si + 0x4fde], 0               
    8822  mov word ptr [bp], ax                       
    8825  jne L_8881                                  
    8827  cmp word ptr [si + 0x4fe4], 0               
    882C  jne L_8881                                  
    882E  mov word ptr [0x5014], 0                    
    8834  call sub_4939                               
    8837  call sub_2C90                               
    883A  call sub_3E2D                               
    883D  mov ax, word ptr [0x5014]                   
    8840  cmp ax, 8                                   
    8843  jge L_8868                                  
    8845  mov bx, 8                                   
    8848  sub bx, ax                                  
    884A  mov ax, bx                                  
    884C  mov cx, 5                                   
    884F  imul cx                                     
    8851  mov word ptr [bp + 4], ax                   
L_8854:
    8854  cmp word ptr [bp + 4], 0                    
    8858  jle L_8868                                  
    885A  mov ax, 1                                   
    885D  push ax                                     
    885E  call sub_023F                               
    8861  mov sp, bp                                  
    8863  dec word ptr [bp + 4]                       
    8866  jmp L_8854                                  
L_8868:
    8868  mov ax, word ptr [0x5014]                   
    886B  cmp ax, 8                                   
    886E  jle L_8879                                  
    8870  sub ax, 8                                   
    8873  push ax                                     
    8874  call sub_3AEF                               
    8877  mov sp, bp                                  
L_8879:
    8879  call sub_8B55                               
    887C  call sub_89F2                               
    887F  jmp L_8814                                  
L_8881:
    8881  call sub_4926                               
    8884  call sub_7A63                               
    8887  mov word ptr [bp + 4], 0x14                 
L_888C:
    888C  call sub_47F8                               
    888F  test ax, ax                                 
    8891  jne L_8899                                  
    8893  cmp word ptr [bp + 4], 0                    
    8897  je L_88DD                                   
L_8899:
    8899  mov ax, word ptr [bp + 4]                   
    889C  test ax, ax                                 
    889E  je L_88A3                                   
    88A0  dec word ptr [bp + 4]                       
L_88A3:
    88A3  mov word ptr [0x5014], 0                    
    88A9  call sub_3E2D                               
    88AC  call sub_4939                               
    88AF  call sub_2C90                               
    88B2  mov ax, word ptr [0x5014]                   
    88B5  cmp ax, 8                                   
    88B8  jge L_888C                                  
    88BA  mov bx, 8                                   
    88BD  sub bx, ax                                  
    88BF  mov ax, bx                                  
    88C1  mov cx, 5                                   
    88C4  imul cx                                     
    88C6  mov word ptr [bp + 4], ax                   
L_88C9:
    88C9  cmp word ptr [bp + 4], 0                    
    88CD  jle L_888C                                  
    88CF  mov ax, 1                                   
    88D2  push ax                                     
    88D3  call sub_023F                               
    88D6  mov sp, bp                                  
    88D8  dec word ptr [bp + 4]                       
    88DB  jmp L_88C9                                  
L_88DD:
    88DD  call sub_72D7                               
    88E0  call sub_4EE3                               
    88E3  call sub_5575                               
    88E6  call sub_3D2F                               
    88E9  call sub_6BCA                               
    88EC  call sub_2C58                               
    88EF  mov cl, 3                                   
    88F1  mov ax, word ptr [0x500c]                   
    88F4  shl ax, cl                                  
    88F6  mov si, ax                                  
    88F8  cmp word ptr [si + 0x4fe4], 0               
    88FD  je L_8902                                   
    88FF  call sub_7310                               
L_8902:
    8902  call sub_5A94                               
    8905  test ax, ax                                 
    8907  jne L_892A                                  
    8909  mov cl, 3                                   
    890B  mov ax, word ptr [0x500c]                   
    890E  shl ax, cl                                  
    8910  mov si, ax                                  
    8912  inc word ptr [si + 0x4fe2]                  
    8916  cmp word ptr [si + 0x4fe2], 0x3e8           
    891C  mov word ptr [bp], ax                       
    891F  jle L_8927                                  
    8921  mov word ptr [si + 0x4fe2], 0x3e8           
L_8927:
    8927  call sub_89A4                               
L_892A:
    892A  mov cl, 3                                   
    892C  mov ax, word ptr [0x500c]                   
    892F  shl ax, cl                                  
    8931  mov si, ax                                  
    8933  mov word ptr [bp], ax                       
    8936  cmp word ptr [si + 0x4fde], 0               
    893B  je L_8957                                   
    893D  dec word ptr [si + 0x4fe0]                  
    8941  call sub_6345                               
    8944  mov cl, 3                                   
    8946  mov ax, word ptr [0x500c]                   
    8949  shl ax, cl                                  
    894B  mov si, ax                                  
    894D  cmp word ptr [si + 0x4fe0], 0               
    8952  jne L_8957                                  
    8954  call sub_610B                               
L_8957:
    8957  mov cl, 3                                   
    8959  mov ax, word ptr [0x500c]                   
    895C  shl ax, cl                                  
    895E  mov si, ax                                  
    8960  mov word ptr [bp], ax                       
    8963  cmp word ptr [si + 0x4fe4], 0               
    8968  je L_897F                                   
    896A  inc word ptr [si + 0x4fe2]                  
    896E  cmp word ptr [si + 0x4fe2], 0x3e8           
    8974  jle L_897C                                  
    8976  mov word ptr [si + 0x4fe2], 0x3e8           
L_897C:
    897C  call sub_89A4                               
L_897F:
    897F  add sp, 6                                   
    8982  pop bp                                      
    8983  ret                                         

;----------------------------------------------------------------------------
sub_8984:
    8984  push bp                                     
    8985  sub sp, 2                                   
    8988  mov bp, sp                                  
    898A  cmp word ptr [0x500e], 1                    
    898F  jne L_8999                                  
    8991  mov word ptr [0x500e], 2                    
    8997  jmp L_899F                                  
L_8999:
    8999  mov word ptr [0x500e], 1                    
L_899F:
    899F  add sp, 2                                   
    89A2  pop bp                                      
    89A3  ret                                         

;----------------------------------------------------------------------------
sub_89A4:
    89A4  push bp                                     
    89A5  sub sp, 2                                   
    89A8  mov bp, sp                                  
    89AA  mov cl, 3                                   
    89AC  mov ax, word ptr [0x500c]                   
    89AF  shl ax, cl                                  
    89B1  mov si, ax                                  
    89B3  mov word ptr [si + 0x4fe4], 0               
    89B9  call sub_6A48                               
    89BC  call sub_56E8                               
    89BF  call sub_3B31                               
    89C2  mov word ptr [0x5010], 1                    
    89C8  add sp, 2                                   
    89CB  pop bp                                      
    89CC  ret                                         

;----------------------------------------------------------------------------
sub_89CD:
    89CD  push bp                                     
    89CE  mov bp, sp                                  
    89D0  call sub_1826                               
    89D3  call sub_6B31                               
    89D6  call sub_3C93                               
    89D9  call sub_5777                               
    89DC  call sub_48A0                               
    89DF  call sub_2BC1                               
    89E2  pop bp                                      
    89E3  ret                                         

;----------------------------------------------------------------------------
sub_89E4:
    89E4  push bp                                     
    89E5  mov bp, sp                                  
    89E7  call sub_1A03                               
    89EA  call sub_48A0                               
    89ED  call sub_2BC1                               
    89F0  pop bp                                      
    89F1  ret                                         

;----------------------------------------------------------------------------
sub_89F2:
    89F2  push bp                                     
    89F3  sub sp, 2                                   
    89F6  mov bp, sp                                  
    89F8  call sub_5A94                               
    89FB  test ax, ax                                 
    89FD  je L_8A06                                   
    89FF  call sub_3AA5                               
    8A02  test ax, ax                                 
    8A04  jne L_8A1E                                  
L_8A06:
    8A06  call sub_5660                               
    8A09  test ax, ax                                 
    8A0B  je L_8A1E                                   
    8A0D  mov cl, 3                                   
    8A0F  mov ax, word ptr [0x500c]                   
    8A12  shl ax, cl                                  
    8A14  mov si, ax                                  
    8A16  mov word ptr [si + 0x4fe4], 1               
    8A1C  jmp L_8A2D                                  
L_8A1E:
    8A1E  mov cl, 3                                   
    8A20  mov ax, word ptr [0x500c]                   
    8A23  shl ax, cl                                  
    8A25  mov si, ax                                  
    8A27  mov word ptr [si + 0x4fe4], 0               
L_8A2D:
    8A2D  add sp, 2                                   
    8A30  pop bp                                      
    8A31  ret                                         

;----------------------------------------------------------------------------
sub_8A32:
    8A32  push bp                                     
    8A33  mov bp, sp                                  
    8A35  inc word ptr [0x5014]                       
    8A39  pop bp                                      
    8A3A  ret                                         

;----------------------------------------------------------------------------
sub_8A3B:
    8A3B  push bp                                     
    8A3C  mov bp, sp                                  
    8A3E  mov ax, 3                                   
    8A41  push ax                                     
    8A42  xor ax, ax                                  
    8A44  push ax                                     
    8A45  push ax                                     
    8A46  mov ax, 0x506e                              ; "                          "
    8A49  push ax                                     
    8A4A  call sub_11A4                               
    8A4D  mov sp, bp                                  
    8A4F  mov ax, 3                                   
    8A52  push ax                                     
    8A53  xor ax, ax                                  
    8A55  push ax                                     
    8A56  mov ax, 0x134                               
    8A59  push ax                                     
    8A5A  mov ax, 0x5089                              
    8A5D  push ax                                     
    8A5E  call sub_11A4                               
    8A61  mov sp, bp                                  
    8A63  pop bp                                      
    8A64  ret                                         

;----------------------------------------------------------------------------
sub_8A65:
    8A65  push bp                                     
    8A66  sub sp, 4                                   
    8A69  mov bp, sp                                  
    8A6B  call sub_8ABD                               
    8A6E  cmp ax, 8                                   
    8A71  mov word ptr [bp + 2], ax                   
    8A74  jle L_8A85                                  
    8A76  mov bx, 4                                   
    8A79  cdq                                         
    8A7A  idiv bx                                     
    8A7C  mov word ptr [bp + 2], dx                   
    8A7F  add dx, 5                                   
    8A82  mov word ptr [bp + 2], dx                   
L_8A85:
    8A85  mov ax, word ptr [bp + 2]                   
    8A88  add sp, 4                                   
    8A8B  pop bp                                      
    8A8C  ret                                         

;----------------------------------------------------------------------------
sub_8A8D:
    8A8D  push bp                                     
    8A8E  sub sp, 2                                   
    8A91  mov bp, sp                                  
    8A93  mov cl, 3                                   
    8A95  mov ax, word ptr [0x500c]                   
    8A98  shl ax, cl                                  
    8A9A  mov si, ax                                  
    8A9C  cmp word ptr [si + 0x4fe2], 0xa             
    8AA1  jle L_8AAB                                  
    8AA3  mov ax, 0xa                                 
    8AA6  add sp, 2                                   
    8AA9  pop bp                                      
    8AAA  ret                                         
L_8AAB:
    8AAB  mov cl, 3                                   
    8AAD  mov ax, word ptr [0x500c]                   
    8AB0  shl ax, cl                                  
    8AB2  mov si, ax                                  
    8AB4  mov ax, word ptr [si + 0x4fe2]              
    8AB8  add sp, 2                                   
    8ABB  pop bp                                      
    8ABC  ret                                         

;----------------------------------------------------------------------------
sub_8ABD:
    8ABD  push bp                                     
    8ABE  sub sp, 2                                   
    8AC1  mov bp, sp                                  
    8AC3  mov cl, 3                                   
    8AC5  mov ax, word ptr [0x500c]                   
    8AC8  shl ax, cl                                  
    8ACA  mov si, ax                                  
    8ACC  mov ax, word ptr [si + 0x4fe2]              
    8AD0  add sp, 2                                   
    8AD3  pop bp                                      
    8AD4  ret                                         

;----------------------------------------------------------------------------
sub_8AD5:
    8AD5  push bp                                     
    8AD6  sub sp, 2                                   
    8AD9  mov bp, sp                                  
    8ADB  mov cl, 3                                   
    8ADD  mov ax, word ptr [0x500c]                   
    8AE0  shl ax, cl                                  
    8AE2  mov si, ax                                  
    8AE4  mov ax, word ptr [bp + 6]                   
    8AE7  mov word ptr [si + 0x4fe2], ax              
    8AEB  add sp, 2                                   
    8AEE  pop bp                                      
    8AEF  ret                                         

;----------------------------------------------------------------------------
sub_8AF0:
    8AF0  push bp                                     
    8AF1  sub sp, 2                                   
    8AF4  mov bp, sp                                  
    8AF6  cmp word ptr [bp + 6], 1                    
    8AFA  jne L_8B04                                  
    8AFC  mov ax, word ptr [0x4fe0]                   
    8AFF  add sp, 2                                   
    8B02  pop bp                                      
    8B03  ret                                         
L_8B04:
    8B04  mov ax, word ptr [0x4fe8]                   
    8B07  add sp, 2                                   
    8B0A  pop bp                                      
    8B0B  ret                                         

;----------------------------------------------------------------------------
sub_8B0C:
    8B0C  push bp                                     
    8B0D  sub sp, 2                                   
    8B10  mov bp, sp                                  
    8B12  cmp word ptr [bp + 6], 1                    
    8B16  jne L_8B1E                                  
    8B18  inc word ptr [0x4fe0]                       
    8B1C  jmp L_8B22                                  
L_8B1E:
    8B1E  inc word ptr [0x4fe8]                       
L_8B22:
    8B22  call sub_7A0B                               
    8B25  add sp, 2                                   
    8B28  pop bp                                      
    8B29  ret                                         

;----------------------------------------------------------------------------
sub_8B2A:
    8B2A  push bp                                     
    8B2B  sub sp, 2                                   
    8B2E  mov bp, sp                                  
    8B30  mov cl, 3                                   
    8B32  mov ax, word ptr [0x500c]                   
    8B35  shl ax, cl                                  
    8B37  mov si, ax                                  
    8B39  mov ax, word ptr [bp + 6]                   
    8B3C  mov word ptr [si + 0x4fde], ax              
    8B40  add sp, 2                                   
    8B43  pop bp                                      
    8B44  ret                                         

;----------------------------------------------------------------------------
sub_8B45:
    8B45  push bp                                     
    8B46  mov bp, sp                                  
    8B48  mov ax, word ptr [0x500c]                   
    8B4B  pop bp                                      
    8B4C  ret                                         

;----------------------------------------------------------------------------
sub_8B4D:
    8B4D  push bp                                     
    8B4E  mov bp, sp                                  
    8B50  mov ax, word ptr [0x500e]                   
    8B53  pop bp                                      
    8B54  ret                                         

;----------------------------------------------------------------------------
sub_8B55:
    8B55  push bp                                     
    8B56  sub sp, 6                                   
    8B59  mov bp, sp                                  
    8B5B  mov al, byte ptr [0x658]                    
    8B5E  int 0x66                                    
    8B60  cmp ax, 0x39                                
    8B63  mov word ptr [bp], ax                       
    8B66  je L_8B6D                                   
    8B68  cmp ax, 0xb9                                
    8B6B  jne L_8BD8                                  
L_8B6D:
    8B6D  call sub_7CB3                               
    8B70  mov ax, 0x28                                
    8B73  push ax                                     
    8B74  call sub_7FA2                               
    8B77  mov sp, bp                                  
    8B79  call sub_7E7C                               
    8B7C  call sub_8A3B                               
    8B7F  mov ax, 1                                   
    8B82  push ax                                     
    8B83  xor ax, ax                                  
    8B85  push ax                                     
    8B86  mov ax, 0x50                                
    8B89  push ax                                     
    8B8A  mov ax, 0x508b                              ; "MIKEL SOFT 90"
    8B8D  push ax                                     
    8B8E  call sub_11A4                               
    8B91  mov sp, bp                                  
L_8B93:
    8B93  mov al, byte ptr [0x658]                    
    8B96  xor ah, ah                                  
    8B98  cmp ax, 0x39                                
    8B9B  jne L_8BA5                                  
    8B9D  mov ax, word ptr [bp + 4]                   
    8BA0  mov word ptr [bp + 4], ax                   
    8BA3  jmp L_8B93                                  
L_8BA5:
    8BA5  mov al, byte ptr [0x658]                    
    8BA8  xor ah, ah                                  
    8BAA  and ax, 0x80                                
    8BAD  je L_8BB7                                   
    8BAF  mov ax, word ptr [bp + 4]                   
    8BB2  mov word ptr [bp + 4], ax                   
    8BB5  jmp L_8BA5                                  
L_8BB7:
    8BB7  call sub_8A3B                               
    8BBA  call sub_62D0                               
    8BBD  xor ax, ax                                  
    8BBF  push ax                                     
    8BC0  call sub_5FA1                               
    8BC3  mov sp, bp                                  
    8BC5  call sub_6345                               
    8BC8  mov ax, 0xc8                                
    8BCB  push ax                                     
    8BCC  call sub_023F                               
    8BCF  mov sp, bp                                  
    8BD1  mov byte ptr [0x658], 0                     
    8BD6  jmp L_8BDB                                  
L_8BD8:
    8BD8  call sub_7CBE                               
L_8BDB:
    8BDB  add sp, 6                                   
    8BDE  pop bp                                      
    8BDF  ret                                         

;----------------------------------------------------------------------------
sub_8BE0:
    8BE0  push bp                                     
    8BE1  sub sp, 2                                   
    8BE4  mov bp, sp                                  
L_8BE6:
    8BE6  mov ax, word ptr [bp]                       
    8BE9  mov word ptr [bp], ax                       
    8BEC  jmp L_8BE6                                  

;----------------------------------------------------------------------------
sub_8BEE:
    8BEE  push bp                                     
    8BEF  sub sp, 2                                   
    8BF2  mov bp, sp                                  
    8BF4  call sub_8BE0                               
    8BF7  add sp, 2                                   
    8BFA  pop bp                                      
    8BFB  ret                                         

;----------------------------------------------------------------------------
sub_8BFC:
    8BFC  push bp                                     
    8BFD  sub sp, 4                                   
    8C00  mov bp, sp                                  
    8C02  mov word ptr [bp], ax                       
    8C05  or ax, bx                                   
    8C07  je L_8C68                                   
    8C09  mov word ptr [bp + 2], cx                   
    8C0C  or cx, dx                                   
    8C0E  je L_8C64                                   
    8C10  mov ax, word ptr [bp]                       
    8C13  mov cx, word ptr [bp + 2]                   
    8C16  mov si, ax                                  
    8C18  test si, si                                 
    8C1A  jns L_8C23                                  
    8C1C  not ax                                      
    8C1E  neg bx                                      
    8C20  sbb ax, 0xffff                              
L_8C23:
    8C23  xor si, cx                                  
    8C25  mov word ptr [bp], si                       
    8C28  test cx, cx                                 
    8C2A  jns L_8C33                                  
    8C2C  not cx                                      
    8C2E  neg dx                                      
    8C30  sbb cx, -1                                  
L_8C33:
    8C33  mov si, 0x20                                
    8C36  mov word ptr [bp + 2], si                   
    8C39  xor si, si                                  
    8C3B  xor di, di                                  
L_8C3D:
    8C3D  shr si, 1                                   
    8C3F  rcr di, 1                                   
    8C41  rcr ax, 1                                   
    8C43  rcr bx, 1                                   
    8C45  jae L_8C4B                                  
    8C47  add di, dx                                  
    8C49  adc si, cx                                  
L_8C4B:
    8C4B  dec word ptr [bp + 2]                       
    8C4E  jne L_8C3D                                  
    8C50  shr ax, 1                                   
    8C52  rcr bx, 1                                   
    8C54  mov si, word ptr [bp]                       
    8C57  test si, si                                 
    8C59  jns L_8C68                                  
    8C5B  not ax                                      
    8C5D  neg bx                                      
    8C5F  sbb ax, 0xffff                              
    8C62  jmp L_8C68                                  
L_8C64:
    8C64  xor ax, ax                                  
    8C66  xor bx, bx                                  
L_8C68:
    8C68  add sp, 4                                   
    8C6B  pop bp                                      
    8C6C  ret                                         

;----------------------------------------------------------------------------
sub_8C6D:
    8C6D  push bp                                     
    8C6E  mov bp, sp                                  
    8C70  push word ptr [bp + 6]                      
    8C73  push word ptr [bp + 4]                      
    8C76  call sub_0172                               
    8C79  mov sp, bp                                  
    8C7B  pop bp                                      
    8C7C  ret                                         

;----------------------------------------------------------------------------
sub_8C7D:
    8C7D  push bp                                     
    8C7E  sub sp, 4                                   
    8C81  mov bp, sp                                  
    8C83  mov word ptr [bp], cx                       
    8C86  or cx, dx                                   
    8C88  jne L_8C91                                  
    8C8A  xor ax, ax                                  
    8C8C  xor bx, bx                                  
    8C8E  jmp L_8D28                                  
L_8C91:
    8C91  mov word ptr [bp + 2], ax                   
    8C94  or ax, bx                                   
    8C96  jne L_8C9F                                  
    8C98  xor cx, cx                                  
    8C9A  xor dx, dx                                  
    8C9C  jmp L_8D28                                  
L_8C9F:
    8C9F  mov cx, word ptr [bp]                       
    8CA2  mov ax, word ptr [bp + 2]                   
    8CA5  mov si, ax                                  
    8CA7  test si, si                                 
    8CA9  jns L_8CB2                                  
    8CAB  not ax                                      
    8CAD  neg bx                                      
    8CAF  sbb ax, 0xffff                              
L_8CB2:
    8CB2  xor si, cx                                  
    8CB4  mov word ptr [bp], si                       
    8CB7  xor si, si                                  
    8CB9  test cx, cx                                 
    8CBB  jns L_8CC4                                  
    8CBD  not cx                                      
    8CBF  neg dx                                      
    8CC1  sbb cx, -1                                  
L_8CC4:
    8CC4  jne L_8CEB                                  
    8CC6  test dx, dx                                 
    8CC8  js L_8CE3                                   
    8CCA  mov di, 0x20                                
L_8CCD:
    8CCD  shl bx, 1                                   
    8CCF  rcl ax, 1                                   
    8CD1  rcl si, 1                                   
    8CD3  cmp si, dx                                  
    8CD5  jb L_8CDA                                   
    8CD7  sub si, dx                                  
    8CD9  inc bx                                      
L_8CDA:
    8CDA  dec di                                      
    8CDB  jne L_8CCD                                  
    8CDD  xor cx, cx                                  
    8CDF  mov dx, si                                  
    8CE1  jmp L_8D0C                                  
L_8CE3:
    8CE3  shl bx, 1                                   
    8CE5  rcl ax, 1                                   
    8CE7  shl dx, 1                                   
    8CE9  rcl cx, 1                                   
L_8CEB:
    8CEB  mov di, 0x10                                
L_8CEE:
    8CEE  shl bx, 1                                   
    8CF0  rcl ax, 1                                   
    8CF2  rcl si, 1                                   
    8CF4  cmp si, cx                                  
    8CF6  jb L_8D03                                   
    8CF8  jne L_8CFE                                  
    8CFA  cmp ax, dx                                  
    8CFC  jb L_8D03                                   
L_8CFE:
    8CFE  sub ax, dx                                  
    8D00  sbb si, cx                                  
    8D02  inc bx                                      
L_8D03:
    8D03  dec di                                      
    8D04  jne L_8CEE                                  
    8D06  mov cx, si                                  
    8D08  mov dx, ax                                  
    8D0A  xor ax, ax                                  
L_8D0C:
    8D0C  test word ptr [bp], 0x8000                  
    8D11  je L_8D1A                                   
    8D13  not ax                                      
    8D15  neg bx                                      
    8D17  sbb ax, 0xffff                              
L_8D1A:
    8D1A  test word ptr [bp + 2], 0x8000              
    8D1F  je L_8D28                                   
    8D21  not cx                                      
    8D23  neg dx                                      
    8D25  sbb cx, -1                                  
L_8D28:
    8D28  add sp, 4                                   
    8D2B  pop bp                                      
    8D2C  ret                                         

;----------------------------------------------------------------------------
sub_8D2D:
    8D2D  push bp                                     
    8D2E  sub sp, 4                                   
    8D31  mov bp, sp                                  
L_8D33:
    8D33  mov si, word ptr [bp + 8]                   
    8D36  inc word ptr [bp + 8]                       
    8D39  mov di, word ptr [bp + 0xa]                 
    8D3C  inc word ptr [bp + 0xa]                     
    8D3F  mov al, byte ptr [di]                       
    8D41  mov byte ptr [si], al                       
    8D43  test al, al                                 
    8D45  jne L_8D33                                  
    8D47  add sp, 4                                   
    8D4A  pop bp                                      
    8D4B  ret                                         

;----------------------------------------------------------------------------
sub_8D4C:
    8D4C  push bp                                     
    8D4D  sub sp, 0x14                                
    8D50  mov bp, sp                                  
    8D52  mov si, word ptr [bp + 0x18]                
    8D55  mov byte ptr [si], 0                        
    8D58  cmp word ptr [bp + 0x1c], 2                 
    8D5C  jge L_8D65                                  
    8D5E  xor ax, ax                                  
    8D60  add sp, 0x14                                
    8D63  pop bp                                      
    8D64  ret                                         
L_8D65:
    8D65  mov word ptr [bp + 4], 0xb                  
L_8D6A:
    8D6A  mov ax, word ptr [bp + 4]                   
    8D6D  dec ax                                      
    8D6E  mov si, ax                                  
    8D70  mov word ptr [bp + 4], ax                   
    8D73  mov ax, word ptr [bp + 0x1a]                
    8D76  mov bx, 0xa                                 
    8D79  xor dx, dx                                  
    8D7B  div bx                                      
    8D7D  add dx, 0x30                                
    8D80  mov byte ptr [bp + si + 8], dl              
    8D83  mov ax, word ptr [bp + 0x1a]                
    8D86  xor dx, dx                                  
    8D88  div bx                                      
    8D8A  mov word ptr [bp + 0x1a], ax                
    8D8D  cmp word ptr [bp + 0x1a], 0                 
    8D91  jne L_8D6A                                  
    8D93  mov ax, 0xb                                 
    8D96  mov bx, word ptr [bp + 4]                   
    8D99  sub ax, bx                                  
    8D9B  mov cx, word ptr [bp + 0x1c]                
    8D9E  cmp ax, cx                                  
    8DA0  mov word ptr [bp], ax                       
    8DA3  jl L_8DAB                                   
    8DA5  inc ax                                      
    8DA6  sub ax, cx                                  
    8DA8  add word ptr [bp + 4], ax                   
L_8DAB:
    8DAB  mov word ptr [bp + 6], 0                    
L_8DB0:
    8DB0  mov ax, word ptr [bp + 4]                   
    8DB3  cmp ax, 0xb                                 
    8DB6  jge L_8DCD                                  
    8DB8  mov si, word ptr [bp + 0x18]                
    8DBB  add si, word ptr [bp + 6]                   
    8DBE  inc word ptr [bp + 4]                       
    8DC1  mov di, ax                                  
    8DC3  mov al, byte ptr [bp + di + 8]              
    8DC6  mov byte ptr [si], al                       
    8DC8  inc word ptr [bp + 6]                       
    8DCB  jmp L_8DB0                                  
L_8DCD:
    8DCD  mov ax, word ptr [bp + 6]                   
    8DD0  mov si, word ptr [bp + 0x18]                
    8DD3  add si, ax                                  
    8DD5  mov byte ptr [si], 0                        
    8DD8  add sp, 0x14                                
    8DDB  pop bp                                      
    8DDC  ret                                         

;----------------------------------------------------------------------------
sub_8DDD:
    8DDD  push bp                                     
    8DDE  mov bp, sp                                  
    8DE0  mov dx, word ptr [bp + 4]                   
    8DE3  in al, dx                                   
    8DE4  xor ah, ah                                  
    8DE6  pop bp                                      
    8DE7  ret                                         

;----------------------------------------------------------------------------
sub_8DE8:
    8DE8  push bp                                     
    8DE9  mov bp, sp                                  
    8DEB  mov dx, word ptr [bp + 4]                   
    8DEE  mov ax, word ptr [bp + 6]                   
    8DF1  out dx, al                                  
    8DF2  pop bp                                      
    8DF3  ret                                         

;----------------------------------------------------------------------------
sub_8DF4:
    8DF4  push bp                                     
    8DF5  sub sp, 4                                   
    8DF8  mov bp, sp                                  
L_8DFA:
    8DFA  mov si, word ptr [bp + 8]                   
    8DFD  mov al, byte ptr [si]                       
    8DFF  xor ah, ah                                  
    8E01  test ax, ax                                 
    8E03  je L_8E0A                                   
    8E05  inc word ptr [bp + 8]                       
    8E08  jmp L_8DFA                                  
L_8E0A:
    8E0A  mov si, word ptr [bp + 8]                   
    8E0D  inc word ptr [bp + 8]                       
    8E10  mov di, word ptr [bp + 0xa]                 
    8E13  inc word ptr [bp + 0xa]                     
    8E16  mov al, byte ptr [di]                       
    8E18  mov byte ptr [si], al                       
    8E1A  test al, al                                 
    8E1C  jne L_8E0A                                  
    8E1E  add sp, 4                                   
    8E21  pop bp                                      
    8E22  ret                                         

;----------------------------------------------------------------------------
sub_8E23:
    8E23  push ax                                     
    8E24  xor ax, cx                                  
    8E26  pop ax                                      
    8E27  push ax                                     
    8E28  js L_8E39                                   
    8E2A  sub ax, cx                                  
    8E2C  jne L_8E3C                                  
    8E2E  xor ax, ax                                  
    8E30  cmp bx, dx                                  
    8E32  je L_8E3C                                   
    8E34  ja L_8E39                                   
    8E36  dec ax                                      
    8E37  jmp L_8E3C                                  
L_8E39:
    8E39  or ax, 0x7fff                               
L_8E3C:
    8E3C  test ax, ax                                 
    8E3E  pop ax                                      
    8E3F  ret                                         
    8E40  db 43, 6F, 70, 79, 72, 69, 67, 68, 74, 28, 43, 29, 20, 31, 39, 38
    8E50  db 33, 20, 57, 69, 6E, 64, 6D, 69, 6C, 6C, 20, 53, 6F, 66, 74, 77
    8E60  db 61, 72, 65, 20, 49, 6E, 63, 2E
