!************************************************************************!
!*									*!
!*	Character codes for Alps plotter in Audiostar			*!
!*									*!
!************************************************************************!
!
! The character table has variable length entries for the characters.
! The table 'chradd', indexed with a (modified) ASCII-code, produces the
! offset in 'chrtab' where the code of a particular character starts.
! The last code byte of a character has its MSB set to enable finding the
! end of a character entry.
! Each code byte represents 1 line of the character. The origin of the line
! is the current position of the plotter pen. The origin of a character is
! its lower left corner. The last line of a character ends in its lower
! right corner, i.e. the origin of the next character (character spacing
! is included in the character codes).
! The byte is coded as follows:
! bit 7 (MSB)	:	0,except for last code of a character
!     6		:	0=pen up, 1=pen down
!     5,4,3	:	direction:
!			Y+	:	110
!			Y-	:	001
!			X+	:	100
!			X-	:	011
!			Y+,X+	:	111
!			Y-,X-	:	000
!			Y+,X-	:	101
!			Y-,X+	:	010
!			Codes for opposite directions are inverse of each other
!			so reverse drawing is easily accomplished.
!     2,1,0	:	line length in steps:
!			000 - 111 : 1 - 8 steps
!
!
	.define	chradd
	.sect	.data

rdelim:	.data1	0b10000000	!table delimiter for reverse plotting

chrtab:
A:
	.data1	0b01100011
	.data1	0b01010001
	.data1	0b01000001
	.data1	0b01011011
	.data1	0b01100010
	.data1	0b01110011
	.data1	0b00000010
	.data1	0b10001010

B:
	.data1	0b01100101
	.data1	0b01001010
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110010
	.data1	0b01001010
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110010
	.data1	0b10001101

C:
	.data1	0b00010011
	.data1	0b00100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b01011011
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b00000000
	.data1	0b10001000

D:
	.data1	0b01100101
	.data1	0b01001010
	.data1	0b01000000
	.data1	0b01011011
	.data1	0b01101000
	.data1	0b01110010
	.data1	0b10001101

E:
	.data1	0b01100101
	.data1	0b01001011
	.data1	0b00011001
	.data1	0b00101000
	.data1	0b01110010
	.data1	0b01011010
	.data1	0b01001011
	.data1	0b10001001

F:
	.data1	0b01100101
	.data1	0b01001011
	.data1	0b00011001
	.data1	0b00101000
	.data1	0b01110010
	.data1	0b00000010
	.data1	0b10001010

G:
	.data1	0b00010001
	.data1	0b00100000
	.data1	0b01001001
	.data1	0b01011001
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b00000001
	.data1	0b10011010

H:
	.data1	0b01100101
	.data1	0b01011010
	.data1	0b01001011
	.data1	0b01100010
	.data1	0b01011101
	.data1	0b10001001

I:
	.data1	0b00001000
	.data1	0b01001001
	.data1	0b01110000
	.data1	0b01100101
	.data1	0b01110000
	.data1	0b01001001
	.data1	0b00000010
	.data1	0b10011010

J:
	.data1	0b00010000
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100100
	.data1	0b00000001
	.data1	0b10011011

K:
	.data1	0b01100101
	.data1	0b00001011
	.data1	0b01101011
	.data1	0b01010000
	.data1	0b01000010
	.data1	0b10001001

L:
	.data1	0b01100101
	.data1	0b01011101
	.data1	0b01001011
	.data1	0b10001001

M:
	.data1	0b01100101
	.data1	0b01000001
	.data1	0b01010001
	.data1	0b01011101
	.data1	0b10001001

N:
	.data1	0b01100101
	.data1	0b01011000
	.data1	0b01000011
	.data1	0b01011000
	.data1	0b01100101
	.data1	0b00000001
	.data1	0b10011011

O:
	.data1	0b00100000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011011
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b00000000
	.data1	0b10001100

P:
	.data1	0b01100101
	.data1	0b01001010
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110010
	.data1	0b00000010
	.data1	0b10001010

Q:
	.data1	0b00100000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011011
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b00010000
	.data1	0b00001000
	.data1	0b01000001
	.data1	0b10001001

R:
	.data1	0b01100101
	.data1	0b01001010
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110010
	.data1	0b01001000
	.data1	0b01000010
	.data1	0b10001001

S:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b01100000
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b00000001
	.data1	0b10011010

T:
	.data1	0b00100101
	.data1	0b01001011
	.data1	0b01110001
	.data1	0b01011101
	.data1	0b10001011

U:
	.data1	0b00100101
	.data1	0b01011100
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100100
	.data1	0b00000001
	.data1	0b10011011

V:
	.data1	0b00100101
	.data1	0b01011011
	.data1	0b01000001
	.data1	0b01010001
	.data1	0b01100011
	.data1	0b00000001
	.data1	0b10011011

W:
	.data1	0b00100101
	.data1	0b01011101
	.data1	0b01010001
	.data1	0b01000001
	.data1	0b01100101
	.data1	0b00000001
	.data1	0b10011011

X:
	.data1	0b01100000
	.data1	0b01010011
	.data1	0b01100000
	.data1	0b00110011
	.data1	0b01011000
	.data1	0b01000011
	.data1	0b01011000
	.data1	0b10001001

Y:
	.data1	0b00100101
	.data1	0b01000001
	.data1	0b01010001
	.data1	0b01101001
	.data1	0b01011011
	.data1	0b10001011

Z:
	.data1	0b00100101
	.data1	0b01001011
	.data1	0b01011000
	.data1	0b01101011
	.data1	0b01011000
	.data1	0b01001011
	.data1	0b10001001

n0:
	.data1	0b00100000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011011
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b01010011
	.data1	0b00000001
	.data1	0b10011010

n1:
	.data1	0b00010000
	.data1	0b00100011
	.data1	0b01010000
	.data1	0b01011101
	.data1	0b01110000
	.data1	0b01001001
	.data1	0b10001010

n2:
	.data1	0b00100100
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101011
	.data1	0b01001011
	.data1	0b10001001

n3:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b00000100
	.data1	0b10001000

n4:
	.data1	0b00001010
	.data1	0b01100101
	.data1	0b01101010
	.data1	0b01011000
	.data1	0b01001011
	.data1	0b10000001

n5:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100001
	.data1	0b01111000
	.data1	0b01110010
	.data1	0b01100001
	.data1	0b01001011
	.data1	0b00000001
	.data1	0b10011011

n6:
	.data1	0b00100010
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011001
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b00000001
	.data1	0b10011010

n7:
	.data1	0b01010011
	.data1	0b01100001
	.data1	0b01110011
	.data1	0b10000101

n8:
	.data1	0b00001000
	.data1	0b01111000
	.data1	0b01100000
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b10001100

n9:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100011
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b00000001
	.data1	0b10011001

a:
	.data1	0b00100010
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011001
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b01100000
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01011001
	.data1	0b10001010

b:
	.data1	0b01100010
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011001
	.data1	0b01101000
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01100100
	.data1	0b10000101

c:
	.data1	0b00010000
	.data1	0b00001001
	.data1	0b01101000
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01100001
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b10000010

d:
	.data1	0b00001010
	.data1	0b01100010
	.data1	0b01111000
	.data1	0b01110000
	.data1	0b01101000
	.data1	0b01011001
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100100
	.data1	0b00000010
	.data1	0b10011010

e:
	.data1	0b00100001
	.data1	0b01001010
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110000
	.data1	0b01101000
	.data1	0b01011001
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b10001010

f:
	.data1	0b00001000
	.data1	0b01100100
	.data1	0b01010000
	.data1	0b01000000
	.data1	0b00101001
	.data1	0b01110000
	.data1	0b01001001
	.data1	0b00000010
	.data1	0b10001000

g:
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100010
	.data1	0b01111000
	.data1	0b01110000
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b10000010

h:
	.data1	0b01100101
	.data1	0b01011010
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011010
	.data1	0b10001010

i:
	.data1	0b00001001
	.data1	0b01100010
	.data1	0b00100000
	.data1	0b01100000
	.data1	0b01011000
	.data1	0b10000011

j:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100001
	.data1	0b00100000
	.data1	0b01100000
	.data1	0b01011000
	.data1	0b00000010
	.data1	0b10011000

k:
	.data1	0b01100100
	.data1	0b00000000
	.data1	0b00001001
	.data1	0b01101010
	.data1	0b01010000
	.data1	0b01000001
	.data1	0b10001010

l:
	.data1	0b00010000
	.data1	0b00100011
	.data1	0b01011011
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b10001010

m:
	.data1	0b01100011
	.data1	0b01011000
	.data1	0b01010000
	.data1	0b01000000
	.data1	0b01011010
	.data1	0b01100010
	.data1	0b01010000
	.data1	0b01000000
	.data1	0b01011010
	.data1	0b10001001

n:
	.data1	0b01100011
	.data1	0b01011000
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011010
	.data1	0b10001010

o:
	.data1	0b00100000
	.data1	0b01100001
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011001
	.data1	0b01101000
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b00000000
	.data1	0b10001100

p:
	.data1	0b01100011
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b01101000
	.data1	0b01110001
	.data1	0b00000001
	.data1	0b10001011

q:
	.data1	0b00010010
	.data1	0b01011000
	.data1	0b01101000
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01100000
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b01011010
	.data1	0b01110000
	.data1	0b01001001
	.data1	0b10001001

r:
	.data1	0b01100011
	.data1	0b01011000
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b10000010

s:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01111000
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b01000000
	.data1	0b10000010

t:
	.data1	0b00010000
	.data1	0b00001001
	.data1	0b01101000
	.data1	0b01110000
	.data1	0b01100101
	.data1	0b00101000
	.data1	0b00011000
	.data1	0b01001001
	.data1	0b10000011

u:
	.data1	0b00100011
	.data1	0b01011010
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100010
	.data1	0b00000010
	.data1	0b10011000

v:
	.data1	0b00100011
	.data1	0b01011001
	.data1	0b01000001
	.data1	0b01010001
	.data1	0b01100001
	.data1	0b00000001
	.data1	0b10011001

w:
	.data1	0b00100011
	.data1	0b01011010
	.data1	0b01000000
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01010000
	.data1	0b01100010
	.data1	0b00000001
	.data1	0b10011001

x:
	.data1	0b01010011
	.data1	0b00110011
	.data1	0b01000011
	.data1	0b10001001

y:
	.data1	0b01010010
	.data1	0b01100000
	.data1	0b00110010
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b00000001
	.data1	0b10001001

z:
	.data1	0b00100011
	.data1	0b01001011
	.data1	0b01101011
	.data1	0b01001011
	.data1	0b10001001

mu:
	.data1	0b01100100
	.data1	0b01011010
	.data1	0b01000000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100010
	.data1	0b01011011
	.data1	0b01010000
	.data1	0b10000001

excl:
	.data1	0b00010000
	.data1	0b00001000
	.data1	0b01011000
	.data1	0b01100000
	.data1	0b00100000
	.data1	0b01100011
	.data1	0b00000011
	.data1	0b10011001

dquot:
	.data1	0b00010000
	.data1	0b00100010
	.data1	0b01100001
	.data1	0b01011001
	.data1	0b00001000
	.data1	0b01100001
	.data1	0b01011001
	.data1	0b10000011

hash:
	.data1	0b00010000
	.data1	0b01100011
	.data1	0b00101000
	.data1	0b01001011
	.data1	0b00111000
	.data1	0b01011011
	.data1	0b00010000
	.data1	0b01110011
	.data1	0b00000001
	.data1	0b10001011

dollar:
	.data1	0b00100000
	.data1	0b01000000
	.data1	0b01001001
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01111000
	.data1	0b01100000
	.data1	0b01010000
	.data1	0b01001001
	.data1	0b01000000
	.data1	0b00111000
	.data1	0b00110000
	.data1	0b01011101
	.data1	0b10001011

percent:
	.data1	0b00100000
	.data1	0b01010011
	.data1	0b00110001
	.data1	0b01110000
	.data1	0b01011000
	.data1	0b01001000
	.data1	0b01100000
	.data1	0b00000001
	.data1	0b00011000
	.data1	0b01011000
	.data1	0b01110000
	.data1	0b01100000
	.data1	0b01001000
	.data1	0b10000001

ampersand:
	.data1	0b00010001
	.data1	0b00001001
	.data1	0b01101001
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01100000
	.data1	0b01010001
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b01000011
	.data1	0b10001001

quote:
	.data1	0b00010001
	.data1	0b00100000
	.data1	0b01010000
	.data1	0b01100001
	.data1	0b01110000
	.data1	0b01011000
	.data1	0b01001000
	.data1	0b00000010
	.data1	0b10011001

lparen:
	.data1	0b00001010
	.data1	0b01110000
	.data1	0b01111000
	.data1	0b01100011
	.data1	0b01010000
	.data1	0b01001000
	.data1	0b00000010
	.data1	0b10011010

rparen:
	.data1	0b00001000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100011
	.data1	0b01111000
	.data1	0b01110000
	.data1	0b00000100
	.data1	0b10011000

star:
	.data1	0b00010000
	.data1	0b00001000
	.data1	0b01100011
	.data1	0b00000000
	.data1	0b01101001
	.data1	0b00100001
	.data1	0b01000001
	.data1	0b00000001
	.data1	0b10001000

plus:
	.data1	0b00010000
	.data1	0b00001000
	.data1	0b01100011
	.data1	0b00101001
	.data1	0b01001011
	.data1	0b00000001
	.data1	0b10011000

comma:
	.data1	0b00001000
	.data1	0b01010000
	.data1	0b01100001
	.data1	0b01110000
	.data1	0b01011000
	.data1	0b01001000
	.data1	0b00000001
	.data1	0b10001001

minus:
	.data1	0b00010000
	.data1	0b00100001
	.data1	0b01001001
	.data1	0b10000010

point:
	.data1	0b00001001
	.data1	0b01100000
	.data1	0b01001000
	.data1	0b01011000
	.data1	0b01110000
	.data1	0b10001011

slash:
	.data1	0b00100000
	.data1	0b01010011
	.data1	0b00000001
	.data1	0b10011010

colon:
	.data1	0b00010000
	.data1	0b01100000
	.data1	0b01001000
	.data1	0b01011000
	.data1	0b01110000
	.data1	0b00100010
	.data1	0b01100000
	.data1	0b01001000
	.data1	0b01011000
	.data1	0b01110000
	.data1	0b00000011
	.data1	0b10001000

scolon:
	.data1	0b00001000
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01110000
	.data1	0b01011000
	.data1	0b01001000
	.data1	0b00100010
	.data1	0b01100000
	.data1	0b01110000
	.data1	0b01011000
	.data1	0b01001000
	.data1	0b10000011

labrack:
	.data1	0b00001010
	.data1	0b01111010
	.data1	0b01010010
	.data1	0b00000010
	.data1	0b10011010

equals:
	.data1	0b00100001
	.data1	0b01001011
	.data1	0b00100001
	.data1	0b01110011
	.data1	0b00000011
	.data1	0b10001001

rabrack:
	.data1	0b01010010
	.data1	0b01111010
	.data1	0b10000101

query:
	.data1	0b00010000
	.data1	0b00001000
	.data1	0b01011000
	.data1	0b01100000
	.data1	0b00100000
	.data1	0b01100000
	.data1	0b01001000
	.data1	0b01010000
	.data1	0b01100000
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b00000011
	.data1	0b10001001

at:
	.data1	0b00010001
	.data1	0b00001000
	.data1	0b01100001
	.data1	0b01110000
	.data1	0b01101000
	.data1	0b01011000
	.data1	0b01000000
	.data1	0b01010001
	.data1	0b01100001
	.data1	0b01111000
	.data1	0b01110001
	.data1	0b01101000
	.data1	0b01011011
	.data1	0b01000000
	.data1	0b01001010
	.data1	0b10001001

lcbrack:
	.data1	0b00001010
	.data1	0b01111000
	.data1	0b01100001
	.data1	0b01110000
	.data1	0b01001000
	.data1	0b01100001
	.data1	0b01010000
	.data1	0b00000010
	.data1	0b10011010

rcbrack:
	.data1	0b00001000
	.data1	0b01010000
	.data1	0b01100001
	.data1	0b01001000
	.data1	0b01110000
	.data1	0b01100001
	.data1	0b01111000
	.data1	0b00000100
	.data1	0b10011000

bar:
	.data1	0b00001001
	.data1	0b01100001
	.data1	0b00100001
	.data1	0b01100001
	.data1	0b00000011
	.data1	0b10011001

tilde:
	.data1	0b00100010
	.data1	0b01010000
	.data1	0b01000001
	.data1	0b01010000
	.data1	0b00000001
	.data1	0b10011000

lsqbrack:
	.data1	0b00001010
	.data1	0b01110001
	.data1	0b01100101
	.data1	0b01001001
	.data1	0b00000010
	.data1	0b10011010

bslash:
	.data1	0b00100100
	.data1	0b01000011
	.data1	0b00000000
	.data1	0b10001000

rsqbrack:
	.data1	0b00001000
	.data1	0b01001001
	.data1	0b01100101
	.data1	0b01110001
	.data1	0b00000100
	.data1	0b10011000

carret:
	.data1	0b00100011
	.data1	0b01010001
	.data1	0b01000001
	.data1	0b00000001
	.data1	0b10011001

undsco:
	.data1	0b01001011
	.data1	0b10001001

space:
	.data1	0b10001101

bprime:
	.data1	0b00010010
	.data1	0b01111000
	.data1	0b01100001
	.data1	0b01001000
	.data1	0b01011000
	.data1	0b01110000
	.data1	0b00000011
	.data1	0b10011000

roman1:
	.data1	0b00010000
	.data1	0b01001001
	.data1	0b01110000
	.data1	0b01100011
	.data1	0b01110000
	.data1	0b01001001
	.data1	0b00000010
	.data1	0b10011001

roman2:
	.data1	0b00100000
	.data1	0b01001011
	.data1	0b00100011
	.data1	0b01110011
	.data1	0b00001000
	.data1	0b01011011
	.data1	0b00001001
	.data1	0b01100011
	.data1	0b00000010
	.data1	0b10011001

roman3:
	.data1	0b00100000
	.data1	0b01001101
	.data1	0b00100011
	.data1	0b01110101
	.data1	0b00001000
	.data1	0b01011011
	.data1	0b00001001
	.data1	0b01100011
	.data1	0b00001001
	.data1	0b01011011
	.data1	0b10000000

roman4:
	.data1	0b00100000
	.data1	0b01001101
	.data1	0b00100011
	.data1	0b01110101
	.data1	0b00001001
	.data1	0b01011010
	.data1	0b01000000
	.data1	0b01010001
	.data1	0b01100001
	.data1	0b00101011
	.data1	0b01100011
	.data1	0b10000100

roman5:
	.data1	0b00100000
	.data1	0b01001011
	.data1	0b00100011
	.data1	0b01110011
	.data1	0b00001000
	.data1	0b01011010
	.data1	0b01000000
	.data1	0b01010000
	.data1	0b01100010
	.data1	0b00000010
	.data1	0b10011001


	.align	2
chradd:
!20H
	.data2	space-chrtab,excl-chrtab,dquot-chrtab,hash-chrtab
	.data2	dollar-chrtab
	.data2	percent-chrtab,ampersand-chrtab,quote-chrtab,lparen-chrtab
	.data2	rparen-chrtab,star-chrtab,plus-chrtab,comma-chrtab,minus-chrtab
	.data2	point-chrtab,slash-chrtab

!30H
	.data2	n0-chrtab,n1-chrtab,n2-chrtab,n3-chrtab,n4-chrtab
	.data2	n5-chrtab,n6-chrtab,n7-chrtab,n8-chrtab,n9-chrtab
	.data2	colon-chrtab,scolon-chrtab,labrack-chrtab,equals-chrtab
	.data2	rabrack-chrtab,query-chrtab

!40H
	.data2	at-chrtab,A-chrtab,B-chrtab,C-chrtab,D-chrtab,E-chrtab,F-chrtab
	.data2	G-chrtab,H-chrtab,I-chrtab,J-chrtab,K-chrtab,L-chrtab,M-chrtab
	.data2	N-chrtab,O-chrtab

!50H
	.data2	P-chrtab,Q-chrtab,R-chrtab,S-chrtab
	.data2	T-chrtab,U-chrtab
	.data2	V-chrtab,W-chrtab,X-chrtab,Y-chrtab,Z-chrtab
	.data2	lsqbrack-chrtab,bslash-chrtab,rsqbrack-chrtab,carret-chrtab
	.data2	undsco-chrtab

!60H
	.data2	bprime-chrtab,a-chrtab,b-chrtab,c-chrtab,d-chrtab,e-chrtab
	.data2	f-chrtab
	.data2	g-chrtab,h-chrtab,i-chrtab,j-chrtab,k-chrtab,l-chrtab,m-chrtab
	.data2	n-chrtab,o-chrtab

!70H
	.data2	p-chrtab,q-chrtab,r-chrtab,s-chrtab
	.data2	t-chrtab,u-chrtab
	.data2	v-chrtab,w-chrtab,x-chrtab,y-chrtab,z-chrtab
	.data2	lcbrack-chrtab,bar-chrtab,rcbrack-chrtab,tilde-chrtab
	.data2	tilde-chrtab	!opvulling

!80H
	.data2	roman1-chrtab,roman2-chrtab,roman3-chrtab,roman4-chrtab
	.data2	roman5-chrtab,mu-chrtab

	.align	2
