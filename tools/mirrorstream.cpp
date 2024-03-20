/*
 * ParOSol: a parallel FE solver for trabecular bone modeling
 * Copyright (C) 2011, Cyril Flaig
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

//g++ -Wall mirrorimage.cpp -o mirrorimage

//3Dmirroring of a textimage.

#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

long origCoord(long x, long sizex) {

    long subcube = x % sizex;
    if (x/sizex % 2 == 1)
    {
        return sizex - 1 - subcube;
    } else {
        return subcube;
    }
}

int main(int argc, char* argv[])
{
  if (argc < 5) {
    cout << "usage: " << argv[0] << " factorx factory factorz infile outfile";
    return 0;
    }
  int scalex = atoi(argv[1]);
  int scaley = atoi(argv[2]);
  int scalez = atoi(argv[3]);
  fstream ifst(argv[4], fstream::in);
  fstream ofst(argv[5], fstream::out);
  int sizex, sizey, sizez;
  ifst >> sizex;
  ifst >> sizey;
  ifst >> sizez;
  int m;
  ifst >> m;
  //cout << "m: " << m << endl;
  double *elas = new double[m];
  for( int i=0; i < m; i++) {
    ifst >> elas[i];
    }

  short *image = new short[sizex*sizey*sizez];
  for (long z =0; z <sizez;z++) {
    for (long y =0; y <sizey;y++) {
      for (long x =0; x <sizex;x++) {
        ifst >> image[(z*sizey+y)*sizex+x];
      }
    }
  }

  int sz = scalez * sizez;
  int sy = scaley * sizey;
  int sx = scalex * sizex;

  long posx, posy, posz;



  ofst << sx <<" ";
  ofst << sy <<" ";
  ofst << sz << endl;
  ofst << m << " ";
  //cout << "m: " << m << endl;
  for( int i=0; i < m; i++) {
    ofst << elas[i] << " ";
  }
  ofst << endl;

  for (long z =0; z <sz;z++) {
    for (long y =0; y <sy;y++) {
      for (long x =0; x <sx;x++) {
          posx = origCoord(x, sizex);
          posy = origCoord(y, sizey);
          posz = origCoord(z, sizez);
          ofst << image[(posz*sizey+posy)*sizex+posx] << " ";
            }
      ofst << endl;
          }
        }


  return 0;
}
