Name:           libbuf
Version:        0.0.1
Release:        alt1
Group:          Other
License:        Public domain
URL:            https://github.com/kzubatov/linux_dev_course/tree/master/10_LibTesting
Source:         %name-%version.tar.gz
Summary:        Growable memory buffers C99 lib

BuildRequires:  make gcc pkg-config libcheck-devel

%description
Dynamically growable memory buffers for C (std::vector for good old C!).

%package devel
Summary:	Development files for libbuf
Group:		Other
Requires:	%name = %version-%release

%description devel
Develop stuff for libbuf.

%prep
%setup

%conf
%configure --disable-static

%build
%make_build

%install
%makeinstall_std
rm -f %buildroot%_libdir/libbuf.la

%check
%make_build check

%files
%_libdir/libbuf.so.*

%files devel
%_includedir/buf.h
%_libdir/libbuf.so

%changelog
* Sun Dec 20 2026 kzubatov <zubatovks@mail.ru> 0.0.1-alt1
- Initial and final release

