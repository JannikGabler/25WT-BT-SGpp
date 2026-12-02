# WP-100 placement matrix (placement.py; v-* = variant builds of HEAD, -old = commit 45640c71f = WP-99-before)

```
WP-92-before                 dsg_row_loop    0xa1680 size=0xf57 lto_priv endbr=Y loop 0xa1f9e (+0x91e) %32=30 %64=30 %4K=0xf9e len=279 hash=7c4708679a
WP-92-before                 sg_sumOverRows  0xa4410 size=0x71d -        endbr=Y loop 0xa4608 (+0x1f8) %32= 8 %64= 8 %4K=0x608 len=211 hash=a1ce206d69
WP-92-after                  dsg_row_loop    0xa3740 size=0xf57 lto_priv endbr=Y loop 0xa405e (+0x91e) %32=30 %64=30 %4K=0x05e len=279 hash=7c4708679a
WP-92-after                  sg_sumOverRows  0xa6590 size=0x71d -        endbr=Y loop 0xa6788 (+0x1f8) %32= 8 %64= 8 %4K=0x788 len=211 hash=a1ce206d69
WP-93-before                 dsg_row_loop    0x975c0 size=0xf47 -        endbr=n loop 0x97ece (+0x90e) %32=14 %64=14 %4K=0xece len=279 hash=336ec53162
WP-93-before                 sg_sumOverRows  0xa3650 size=0x71d -        endbr=Y loop 0xa3848 (+0x1f8) %32= 8 %64= 8 %4K=0x848 len=211 hash=a1ce206d69
WP-93-after                  dsg_row_loop    0x97980 size=0xf47 -        endbr=n loop 0x9828e (+0x90e) %32=14 %64=14 %4K=0x28e len=279 hash=336ec53162
WP-93-after                  sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
WP-99-before                 dsg_row_loop    0x9fc80 size=0xf57 lto_priv endbr=Y loop 0xa059e (+0x91e) %32=30 %64=30 %4K=0x59e len=279 hash=7c4708679a
WP-99-before                 sg_sumOverRows  0xa2b20 size=0x71d -        endbr=Y loop 0xa2d18 (+0x1f8) %32=24 %64=24 %4K=0xd18 len=211 hash=a1ce206d69
WP-99-after                  dsg_row_loop    0x975c0 size=0xf47 -        endbr=n loop 0x97ece (+0x90e) %32=14 %64=14 %4K=0xece len=279 hash=336ec53162
WP-99-after                  sg_sumOverRows  0xa3650 size=0x71d -        endbr=Y loop 0xa3848 (+0x1f8) %32= 8 %64= 8 %4K=0x848 len=211 hash=a1ce206d69
WP-100-before                dsg_row_loop    0x97980 size=0xf47 -        endbr=n loop 0x9828e (+0x90e) %32=14 %64=14 %4K=0x28e len=279 hash=336ec53162
WP-100-before                sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
WP-100-after                 dsg_row_loop    0x97dc0 size=0xf57 -        endbr=Y loop 0x986de (+0x91e) %32=30 %64=30 %4K=0x6de len=279 hash=7c4708679a
WP-100-after                 sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
v-1to1                       dsg_row_loop    0x2e0c0 size=0xf57 lto_priv endbr=Y loop 0x2e9de (+0x91e) %32=30 %64=30 %4K=0x9de len=279 hash=7c4708679a
v-1to1                       sg_sumOverRows  0x9b600 size=0x71d -        endbr=Y loop 0x9b7f8 (+0x1f8) %32=24 %64=56 %4K=0x7f8 len=211 hash=a1ce206d69
v-1to1-old                   dsg_row_loop    0x2df00 size=0xf57 lto_priv endbr=Y loop 0x2e81e (+0x91e) %32=30 %64=30 %4K=0x81e len=279 hash=7c4708679a
v-1to1-old                   sg_sumOverRows  0x9c660 size=0x71d -        endbr=Y loop 0x9c858 (+0x1f8) %32=24 %64=24 %4K=0x858 len=211 hash=a1ce206d69
v-al32                       dsg_row_loop    0x98240 size=0xf57 -        endbr=n loop 0x98b4e (+0x90e) %32=14 %64=14 %4K=0xb4e len=279 hash=26602239f5
v-al32                       sg_sumOverRows  0xa4200 size=0x71d -        endbr=Y loop 0xa43f8 (+0x1f8) %32=24 %64=56 %4K=0x3f8 len=211 hash=a1ce206d69
v-al32-old                   dsg_row_loop    0xa05c0 size=0xf77 lto_priv endbr=Y loop 0xa0eee (+0x92e) %32=14 %64=46 %4K=0xeee len=279 hash=aed946a719
v-al32-old                   sg_sumOverRows  0xa3490 size=0x72d -        endbr=Y loop 0xa3688 (+0x1f8) %32= 8 %64= 8 %4K=0x688 len=211 hash=a12595cc2e
v-bal8                       dsg_row_loop    0x97980 size=0xf47 -        endbr=n loop 0x9828e (+0x90e) %32=14 %64=14 %4K=0x28e len=279 hash=336ec53162
v-bal8                       sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
v-bal8-old                   dsg_row_loop    0x9fc80 size=0xf57 lto_priv endbr=Y loop 0xa059e (+0x91e) %32=30 %64=30 %4K=0x59e len=279 hash=7c4708679a
v-bal8-old                   sg_sumOverRows  0xa2b20 size=0x71d -        endbr=Y loop 0xa2d18 (+0x1f8) %32=24 %64=24 %4K=0xd18 len=211 hash=a1ce206d69
v-cfnone                     dsg_row_loop    0x95e80 size=0xf47 -        endbr=n loop 0x9678e (+0x90e) %32=14 %64=14 %4K=0x78e len=279 hash=336ec53162
v-cfnone                     sg_sumOverRows  0xa1c10 size=0x70d -        endbr=n loop 0xa1e04 (+0x1f4) %32= 4 %64= 4 %4K=0xe04 len=211 hash=74cef70928
v-cfnone-old                 dsg_row_loop    0x9e140 size=0xf47 lto_priv endbr=n loop 0x9ea4e (+0x90e) %32=14 %64=14 %4K=0xa4e len=279 hash=336ec53162
v-cfnone-old                 sg_sumOverRows  0xa0fa0 size=0x70d -        endbr=n loop 0xa1194 (+0x1f4) %32=20 %64=20 %4K=0x194 len=211 hash=74cef70928
v-def                        dsg_row_loop    0x97980 size=0xf47 -        endbr=n loop 0x9828e (+0x90e) %32=14 %64=14 %4K=0x28e len=279 hash=336ec53162
v-def                        sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
v-def-plarge                 dsg_row_loop    0x9a000 size=0xf47 -        endbr=n loop 0x9a90e (+0x90e) %32=14 %64=14 %4K=0x90e len=279 hash=336ec53162
v-def-plarge                 sg_sumOverRows  0xa5ed0 size=0x71d -        endbr=Y loop 0xa60c8 (+0x1f8) %32= 8 %64= 8 %4K=0x0c8 len=211 hash=a1ce206d69
v-def-plate                  dsg_row_loop    0x98dc0 size=0xf47 -        endbr=n loop 0x996ce (+0x90e) %32=14 %64=14 %4K=0x6ce len=279 hash=336ec53162
v-def-plate                  sg_sumOverRows  0xa4c90 size=0x71d -        endbr=Y loop 0xa4e88 (+0x1f8) %32= 8 %64= 8 %4K=0xe88 len=211 hash=a1ce206d69
v-def-psmall                 dsg_row_loop    0x97640 size=0xf47 -        endbr=n loop 0x97f4e (+0x90e) %32=14 %64=14 %4K=0xf4e len=279 hash=336ec53162
v-def-psmall                 sg_sumOverRows  0xa3510 size=0x71d -        endbr=Y loop 0xa3708 (+0x1f8) %32= 8 %64= 8 %4K=0x708 len=211 hash=a1ce206d69
v-nocf                       dsg_row_loop    0x97980 size=0xf47 -        endbr=n loop 0x9828e (+0x90e) %32=14 %64=14 %4K=0x28e len=279 hash=336ec53162
v-nocf                       sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
v-nocf-old                   dsg_row_loop    0x9fc80 size=0xf47 lto_priv endbr=n loop 0xa058e (+0x90e) %32=14 %64=14 %4K=0x58e len=279 hash=336ec53162
v-nocf-old                   sg_sumOverRows  0xa2ae0 size=0x71d -        endbr=Y loop 0xa2cd8 (+0x1f8) %32=24 %64=24 %4K=0xcd8 len=211 hash=a1ce206d69
v-one                        dsg_row_loop    0x9b280 size=0xf47 -        endbr=n loop 0x9bb8e (+0x90e) %32=14 %64=14 %4K=0xb8e len=279 hash=336ec53162
v-one                        sg_sumOverRows  0xa0e60 size=0x71d -        endbr=Y loop 0xa1058 (+0x1f8) %32=24 %64=24 %4K=0x058 len=211 hash=a1ce206d69
v-one-old                    dsg_row_loop    0x9b480 size=0xf47 -        endbr=n loop 0x9bd8e (+0x90e) %32=14 %64=14 %4K=0xd8e len=279 hash=336ec53162
v-one-old                    sg_sumOverRows  0xa1550 size=0x71d -        endbr=Y loop 0xa1748 (+0x1f8) %32= 8 %64= 8 %4K=0x748 len=211 hash=a1ce206d69
v-p2align                    dsg_row_loop    0x97980 size=0xf73 -        endbr=n loop 0x9829a (+0x91a) %32=26 %64=26 %4K=0x29a len=279 hash=64de43fbfb
v-p2align                    sg_sumOverRows  0xa3890 size=0x71d -        endbr=Y loop 0xa3a88 (+0x1f8) %32= 8 %64= 8 %4K=0xa88 len=211 hash=a1ce206d69
v-p2align-old                dsg_row_loop    0x9fc80 size=0xf73 lto_priv endbr=Y loop 0xa059a (+0x91a) %32=26 %64=26 %4K=0x59a len=279 hash=bb62d31d3d
v-p2align-old                sg_sumOverRows  0xa2b40 size=0x71d -        endbr=Y loop 0xa2d38 (+0x1f8) %32=24 %64=56 %4K=0xd38 len=211 hash=a1ce206d69
v-used                       dsg_row_loop    0x97dc0 size=0xf57 -        endbr=Y loop 0x986de (+0x91e) %32=30 %64=30 %4K=0x6de len=279 hash=7c4708679a
v-used                       sg_sumOverRows  0xa3850 size=0x71d -        endbr=Y loop 0xa3a48 (+0x1f8) %32= 8 %64= 8 %4K=0xa48 len=211 hash=a1ce206d69
v-used-old                   dsg_row_loop    0x9fc80 size=0xf57 lto_priv endbr=Y loop 0xa059e (+0x91e) %32=30 %64=30 %4K=0x59e len=279 hash=7c4708679a
v-used-old                   sg_sumOverRows  0xa2b20 size=0x71d -        endbr=Y loop 0xa2d18 (+0x1f8) %32=24 %64=24 %4K=0xd18 len=211 hash=a1ce206d69
v-used-plarge                dsg_row_loop    0x9a440 size=0xf57 -        endbr=Y loop 0x9ad5e (+0x91e) %32=30 %64=30 %4K=0xd5e len=279 hash=7c4708679a
v-used-plarge                sg_sumOverRows  0xa5ed0 size=0x71d -        endbr=Y loop 0xa60c8 (+0x1f8) %32= 8 %64= 8 %4K=0x0c8 len=211 hash=a1ce206d69
```
