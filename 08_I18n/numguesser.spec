Name: 		numguesser
Version: 	0.0.1
Release: 	alt1
Group:		Other
License:	MIT
URL:		https://github.com/kzubatov/linux_dev_course/tree/master/08_I18n
Source:		%name-%version.tar.gz
Summary:	Simple cli game guessing your number

BuildRequires:	make gcc gettext gettext-tools

%description
Simple cli game. Think a number and the metal brain will try to guess it.

%prep
%setup 

%build
%configure
%make_build

%install
%makeinstall_std
%find_lang %name

%files -f %name.lang
%_bindir/%name

%doc README

%changelog
* Sun Dec 13 2026 kzubatov <zubatovks@mail.ru> 0.0.1-alt1
- Initial and final release


